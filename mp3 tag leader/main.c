#include <stdio.h>
#include <string.h>
#include "id3v2.h"
#include "edit.h"
#include "view.h"

int main(int argc, char *argv[])
{
    if (argc == 2 && strcmp(argv[1], "-h") == 0)
{
    printf("========================================================\n");
    printf("              HELP MENU\n");
    printf("========================================================\n\n");

    printf("Usage:\n\n");

    printf("    ->To View all tag information in the file.\n");
    printf("       ./a.out -v <filename.mp3>\n\n");

    printf("    ->To Edit a specific tag field.\n");
    printf("       ./a.out -e <filename.mp3> <tag> new content>\n\n");

    printf("       Edit Title\n");
printf("       ./a.out -t <file.mp3> <new title>\n\n");

printf("       Edit Artist\n");
printf("       ./a.out -a <file.mp3> <new artist>\n\n");

printf("       Edit Album\n");
printf("       ./a.out -A <file.mp3> <new album>\n\n");

printf("       Edit Year\n");
printf("       ./a.out -y <file.mp3> <new year>\n\n");

printf("       Edit Content / Genre\n");
printf("       ./a.out -m <file.mp3> <new content>\n\n");

printf("       Edit Comment\n");
printf("       ./a.out -c <file.mp3> <new comment>\n\n");
    printf("    ->To Display this help message.\n");
    printf("       ./a.out -h\n\n");

    printf("Examples:\n");
    printf("    ./a.out -v song.mp3\n");
    printf("    ./a.out -e - song.mp3 TIT2 New Title\n" );
    printf("    ./a.out -t song.mp3 \"New Title\"\n");
printf("    ./a.out -a song.mp3 \"New Artist\"\n");

    return 0;
}
    if (argc == 3 && strcmp(argv[1], "-v") == 0)
        return view_tags(argv[2]);

    if (argc == 4)
{
    if (strcmp(argv[1], "-t") == 0)
    {
        edit_tag(argv[2], "TIT2", argv[3]);
        return 0;
    }

    if (strcmp(argv[1], "-a") == 0)
    {
        edit_tag(argv[2], "TPE1", argv[3]);
        return 0;
    }

    if (strcmp(argv[1], "-A") == 0)
    {
        edit_tag(argv[2], "TALB", argv[3]);
        return 0;
    }

    if (strcmp(argv[1], "-y") == 0)
    {
        edit_tag(argv[2], "TYER", argv[3]);
        return 0;
    }

    if (strcmp(argv[1], "-m") == 0)
    {
        edit_tag(argv[2], "TCON", argv[3]);
        return 0;
    }

    if (strcmp(argv[1], "-c") == 0)
    {
        edit_tag(argv[2], "COMM", argv[3]);
        return 0;
    }
}
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s -v <file.mp3>\n", argv[0]);
    fprintf(stderr, "  %s -e <file.mp3> <tag> \"new content\" \n",
            argv[0]);

    return 1;
}
