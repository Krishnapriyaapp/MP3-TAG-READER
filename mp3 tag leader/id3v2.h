#ifndef ID3V2_H
#define ID3V2_H

#include <stdio.h>
typedef struct
{
    char identifier[4];
    unsigned char version[2];
    unsigned char flags;
    unsigned int tag_size;
} ID3Header;
int validate_id3v2(FILE *fp);

#endif