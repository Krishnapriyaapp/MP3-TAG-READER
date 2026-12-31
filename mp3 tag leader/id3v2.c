#include <stdio.h>
#include "id3v2.h"
int validate_id3v2(FILE *fp)
{
    char id3[3];
    unsigned char version[2];
    unsigned char flags;
unsigned char size[4];
    if (fread(id3, 1, 3, fp) != 3)
    {
        return 0;
    }
    if (id3[0] != 'I' ||
        id3[1] != 'D' ||
        id3[2] != '3')
    {
        return 0;
    }

    if (fread(version, 1, 2, fp) != 2)
    {
        return 0;
    }

    if (version[0] != 0x03 ||
        version[1] != 0x00)
    {
        return 0;
    }
   if (fread(&flags, 1, 1, fp) != 1)
{
    return 0;
}

if (fread(size, 1, 4, fp) != 4)
{
    return 0;
}

printf("Flags: %02X\n", flags);

printf("Tag size bytes: %02X %02X %02X %02X\n",
       size[0], size[1], size[2], size[3]);
    return 1;
}