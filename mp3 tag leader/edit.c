#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "edit.h"
void edit_tag(char *filename, char *tag, char *new_value)
{
    FILE *source;
    FILE *temp;
    unsigned char header[10];
    source = fopen(filename, "rb");
    if (source == NULL)
    {
        printf("Error: Unable to open source file\n");
        return;
    }
    temp = fopen("temp.mp3", "wb");
    if (temp == NULL)
    {
        printf("Error: Unable to create temporary file\n");
        fclose(source);
        return;
    }
    if (fread(header, 1, 10, source) != 10)
    {
        printf("Error reading ID3 header\n");
        fclose(source);
        fclose(temp);
        return;
    }
    unsigned int tag_size;

    tag_size = ((unsigned int)(header[6] & 0x7F) << 21) |
               ((unsigned int)(header[7] & 0x7F) << 14) |
               ((unsigned int)(header[8] & 0x7F) << 7) |
               (header[9] & 0x7F);

    long tag_end = 10 + tag_size;

    printf("10 byte header copied\n");
    printf("ID3 tag size: %u\n", tag_size);
    printf("Selected tag: %s\n", tag);
    printf("New value: %s\n", new_value);
    fwrite(header, 1, 10, temp);
    char frame_id[5];
    unsigned char size_bytes[4];
    unsigned char flags[2];
    unsigned int size;
    int found = 0;

    while (ftell(source) < tag_end)
    {
        if (fread(frame_id, 1, 4, source) != 4)
        {
            break;
        }
        frame_id[4] = '\0';
        if (fread(size_bytes, 1, 4, source) != 4)
        {
            break;
        }
        size = ((unsigned int)size_bytes[0] << 24) |
               ((unsigned int)size_bytes[1] << 16) |
               ((unsigned int)size_bytes[2] << 8) |
               size_bytes[3];

        if (fread(flags, 1, 2, source) != 2)
        {
            break;
        }
        if (size == 0)
        {
            fwrite(frame_id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            int ch;

            while (ftell(source) < tag_end &&
                   (ch = fgetc(source)) != EOF)
            {
                fputc(ch, temp);
            }

            break;
        }

        printf("Frame ID: %s\n", frame_id);
        printf("Frame size: %u\n", size);
        if (strcmp(frame_id, tag) == 0 && found == 0)
        {
            unsigned int new_size;
            unsigned char new_size_bytes[4];
            unsigned char encoding = 0;

            new_size = strlen(new_value) + 1;

            printf("Old frame size: %u\n", size);
            printf("New frame size: %u\n", new_size);
    
            fwrite(frame_id, 1, 4, temp);
            new_size_bytes[0] = (new_size >> 24) & 0xFF;
            new_size_bytes[1] = (new_size >> 16) & 0xFF;
            new_size_bytes[2] = (new_size >> 8) & 0xFF;
            new_size_bytes[3] = new_size & 0xFF;

            fwrite(new_size_bytes, 1, 4, temp);

            fwrite(flags, 1, 2, temp);

            fwrite(&encoding, 1, 1, temp);

            fwrite(new_value, 1, strlen(new_value), temp);

            if (fseek(source, size, SEEK_CUR) != 0)
            {
                printf("Error skipping old frame data\n");

                fclose(source);
                fclose(temp);

                return;
            }

            found = 1;
        }
        else
        {
            unsigned char *data;

            data = malloc(size);

            if (data == NULL)
            {
                printf("Memory allocation failed\n");

                fclose(source);
                fclose(temp);

                return;
            }
            fwrite(frame_id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            if (fread(data, 1, size, source) != size)
            {
                free(data);

                printf("Error reading frame data\n");

                fclose(source);
                fclose(temp);

                return;
            }
            fwrite(data, 1, size, temp);

            free(data);
        }
    }

    if (found == 0)
    {
        printf("Error: Tag %s not found\n", tag);

        fclose(source);
        fclose(temp);

        remove("temp.mp3");

        return;
    }

    long new_tag_end = ftell(temp);
    unsigned int new_tag_size =
        (unsigned int)(new_tag_end - 10);

    printf("New ID3 tag size: %u\n", new_tag_size);
    header[6] = (new_tag_size >> 21) & 0x7F;
    header[7] = (new_tag_size >> 14) & 0x7F;
    header[8] = (new_tag_size >> 7) & 0x7F;
    header[9] = new_tag_size & 0x7F;
    fseek(temp, 0, SEEK_SET);

    fwrite(header, 1, 10, temp);

    fseek(temp, 0, SEEK_END);
    int ch;

    while ((ch = fgetc(source)) != EOF)
    {
        fputc(ch, temp);
    }

    fclose(source);
    fclose(temp);
    
    if (remove(filename) != 0)
    {
        printf("Error: Could not remove original file\n");
        return;
    }

    if (rename("temp.mp3", filename) != 0)
    {
        printf("Error: Could not rename temporary file\n");
        return;
    }

    printf("Tag updated successfully\n");
}