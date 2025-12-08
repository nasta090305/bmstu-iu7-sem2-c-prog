#include "process.h"
#define ARGS_ERROR 53
#define OPEN_FILE_ERROR 2
#define FILE_CONTENTS_ERROR 3
#define EMPTY_FILE_ERROR 4

int main(int argc, char **argv)
{
    int done = 0;
    FILE *f;
    if (argc == 3 && strcmp(argv[1], "t2b") == 0)
    {
        f = fopen(argv[2], "r");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        from_txt_to_bin(f, argv[2]);
        fclose(f);
    }
    if (argc == 3 && strcmp(argv[1], "b2t") == 0)
    {
        printf("%s\n", argv[2]);
        f = fopen(argv[2], "r");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        from_bin_to_txt(f, argv[2]);
        fclose(f);
    }
    if (argc == 5 && strcmp(argv[1], "fb") == 0)
    {
        f = fopen(argv[2], "rb");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        int cur_pos = ftell(f);
        fseek(f, 0, SEEK_END);
        if (ftell(f) % sizeof(student_t) != 0 || ftell(f) == 0)
            return FILE_CONTENTS_ERROR;
        fseek(f, cur_pos, SEEK_SET);
        FILE *output_file = fopen(argv[3], "wb");
        if (find_by_substring(output_file, f, argv[4]) == 1)
            return FILE_CONTENTS_ERROR;
        fseek(output_file, 0, SEEK_END);
        if (ftell(output_file) == 0)
            return EMPTY_FILE_ERROR;
        fclose(output_file);
        done = 1;
        fclose(f);
    }
    if (argc == 3 && strcmp(argv[1], "db") == 0)
    {
        f = fopen(argv[2], "r+b");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        int cur_pos = ftell(f);
        fseek(f, 0, SEEK_END);
        if (ftell(f) % sizeof(student_t) != 0 || ftell(f) == 0)
            return FILE_CONTENTS_ERROR;
        fseek(f, cur_pos, SEEK_SET);
        if (delete_less_than_average(f) == 1)
            return FILE_CONTENTS_ERROR;
        fseek(f, 0, SEEK_END);
        if (ftell(f) == 0)
            return EMPTY_FILE_ERROR;
        done = 1;
        fclose(f);
    }
    if (argc == 3 && strcmp(argv[1], "sb") == 0)
    {
        f = fopen(argv[2], "r+b");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        int cur_pos = ftell(f);
        fseek(f, 0, SEEK_END);
        if (ftell(f) % sizeof(student_t) != 0 || ftell(f) == 0)
            return FILE_CONTENTS_ERROR;
        fseek(f, cur_pos, SEEK_SET);
        if (bubble_sort(f) == 1)
            return FILE_CONTENTS_ERROR;
        if (print_file(f) == 1)
            return FILE_CONTENTS_ERROR;
        done = 1;
        fclose(f);
    }
    if (done)
        return 0;
    else
        return ARGS_ERROR;
}