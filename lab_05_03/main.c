/*
Выбранный целочисленный тип данных - int.
Сортировка пузырьком по возрастанию чисел.
В функциях get_by_pos и put_by_pos ответственность 
за корректность индекса лежит на разработчике.
Ключ для создания файла - "c".
*/

#include "process.h"
#define ARGS_ERROR 53
#define OPEN_FILE_ERROR 2
#define FILE_CONTENTS_ERROR 3

int main(int argc, char **argv)
{
    FILE *f;
    if (argc != 3)
        return ARGS_ERROR;
    if (*argv[1] == 'c')
    {
        f = fopen(argv[2], "wb");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        create_file(f);
    }
    if (*argv[1] == 'p')
    {
        f = fopen(argv[2], "rb");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        int cur_pos = ftell(f);
        fseek(f, 0, SEEK_END);
        if (ftell(f) % sizeof(int) != 0 || ftell(f) == 0)
            return FILE_CONTENTS_ERROR;
        fseek(f, cur_pos, SEEK_SET);
        if (print_file(f) == 1)
            return FILE_CONTENTS_ERROR;
    }
    if (*argv[1] == 's')
    {
        f = fopen(argv[2], "r+b");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        int cur_pos = ftell(f);
        fseek(f, 0, SEEK_END);
        if (ftell(f) % sizeof(int) != 0)
            return FILE_CONTENTS_ERROR;
        fseek(f, cur_pos, SEEK_SET);
        if (bubble_sort(f) == 1)
            return FILE_CONTENTS_ERROR;
    }
    if (strcmp(argv[1], "t2b") == 0)
    {
        f = fopen(argv[2], "r");
        if (f == NULL)
            return OPEN_FILE_ERROR;
        from_txt_to_bin(f, argv[2]);
    }
    if (*argv[1] != 's' && *argv[1] != 'c' && *argv[1] != 'p' && (strcmp(argv[1], "t2b") != 0))
        return ARGS_ERROR;
    fclose(f);
}
