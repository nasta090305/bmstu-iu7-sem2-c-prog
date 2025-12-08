/**
 * @file main.c
 * @author Aleksandrova Anastasiya
 * @brief Функция main, сканирующая файл, сортирующая его и осуществляющая вывод по заданию
 * @version 1.0
 * @date 2023-09-10
 * 
 */
#include "struct.h"
#define ARGS_ERROR 1
#define FILE_ERROR 2
#define CONTENTS_ERROR 3

int main(int argc, char **argv)
{
    FILE *f;
    if (argc == 3 && (strcmp(argv[2], "title") == 0 || strcmp(argv[2], "name") == 0 || strcmp(argv[2], "year") == 0))
    {
        f = fopen(argv[1], "r");
        if (f == NULL)
            return FILE_ERROR;
        movie_t arr[FILE_LEN];
        int arr_len = 0;
        if (scan_array(arr, &arr_len, f, argv[2]) == 1)
            return CONTENTS_ERROR;
        if (arr_len == 0)
            return CONTENTS_ERROR;
        print_array(arr, arr_len);
        fclose(f);
        return 0;
    }
    else if (argc == 4 && (strcmp(argv[2], "title") == 0 || strcmp(argv[2], "name") == 0 || strcmp(argv[2], "year") == 0))
    {
        f = fopen(argv[1], "r");
        if (f == NULL)
            return FILE_ERROR;
        movie_t arr[FILE_LEN];
        int arr_len = 0;
        if (scan_array(arr, &arr_len, f, argv[2]) == 1)
            return CONTENTS_ERROR;
        if (arr_len == 0)
            return CONTENTS_ERROR;
        fclose(f);
        if (strcmp(argv[2], "year") == 0)
        {
            int n = strlen(argv[3]);
            for (int i = 0; i < n; i++)
            {
                int ch = argv[3][i];
                if (! isdigit(ch))
                    return ARGS_ERROR;
            }
        }
        int rc = bin_search(arr, arr_len, argv[2], argv[3]);
        if (rc >= 0)
            printf("%s\n%s\n%d\n", arr[rc].title, arr[rc].name, arr[rc].year);
        else
            printf("Not found\n");
        return 0;
    }
    else
        return ARGS_ERROR;
}
