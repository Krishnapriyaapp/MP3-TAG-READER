#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "view.h"
int view_tags(char *filename)
{
    FILE *fp;
    unsigned char header[10];
    char title[200] = "";
    char artist[200] = "";
    char album[200] = "";
    char year[50] = "";
    char genre[200] = "";
    char comment[200] = "";
    fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("Error: Unable to open file\n");
        return 1;
    }
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("Error reading header\n");
        fclose(fp);
        return 1;
    }
    if (header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3')
    {
        printf("Error: ID3 tag not found\n");
        fclose(fp);
        return 1;
    }
    unsigned int tag_size;
    tag_size = ((unsigned int)(header[6] & 0x7F) << 21) |
               ((unsigned int)(header[7] & 0x7F) << 14) |
               ((unsigned int)(header[8] & 0x7F) << 7) |
               (header[9] & 0x7F);

    long tag_end = 10 + tag_size;

    while (ftell(fp) < tag_end)
    {
        char frame_id[5];
        unsigned char size_bytes[4];
        unsigned char flags[2];
        unsigned int size;

        if (fread(frame_id, 1, 4, fp) != 4)
            break;

        frame_id[4] = '\0';

        if (fread(size_bytes, 1, 4, fp) != 4)
            break;

        size = ((unsigned int)size_bytes[0] << 24) |
               ((unsigned int)size_bytes[1] << 16) |
               ((unsigned int)size_bytes[2] << 8) |
               size_bytes[3];

        if (fread(flags, 1, 2, fp) != 2)
            break;

        if (size == 0)
            break;

        unsigned char *data = malloc(size+1);

        if (data == NULL)
        {
            fclose(fp);
            return 1;
        }

        if(fread(data, 1, size, fp) != size)
        {
            free(data);
            break;
        }

        if (size > 1)
        {
            data[size] = '\0';

            if (strcmp(frame_id, "TIT2") == 0)
                strcpy(title, (char *)(data + 1));

            else if (strcmp(frame_id, "TPE1") == 0)
                strcpy(artist, (char *)(data + 1));

            else if (strcmp(frame_id, "TALB") == 0)
                strcpy(album, (char *)(data + 1));

            else if (strcmp(frame_id, "TYER") == 0)
                strcpy(year, (char *)(data + 1));

            else if (strcmp(frame_id, "TCON") == 0)
                strcpy(genre, (char *)(data + 1));

            else if (strcmp(frame_id, "COMM") == 0)
{
    unsigned int i;
    i = 4;
    while (i<size && data[i] != '\0')
    {
        i++;
    }
    if (i<size)
    {
        i++;
    }
    if (i < size)
    {
        strcpy(comment, (char *)(data + i));
    }
}
        }

        free(data);
    }

    fclose(fp);

    printf("\n");
    printf("File    : %s\n", filename);
    printf("Version : ID3v2.3.0\n");
    printf("-----------------------\n");
    printf("Title   : %s\n", title);
    printf("Artist  : %s\n", artist);
    printf("Album   : %s\n", album);
    printf("Year    : %s\n", year);
    printf("Genre   : %s\n", genre);
    printf("Comment : %s\n", comment);
    return 0;

}