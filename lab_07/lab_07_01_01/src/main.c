/**
 * @file main.c
 * @author Aleksandrova Anastasiya
 * @brief Содержит функцию main, которая считывает числа из файла, при необходимости применяет к полученному массиву
 * функцию-фильтр и выполняет сортировку результата, а затем записывает в другой файл.
 * @version 0.1
 * @date 2023-10-01
 * 
 */
#include "process.h"

int main(int argc, char **argv)
{
    FILE *f;
    FILE *g;
    if (argc == 3 || argc == 4)
    {
        f = fopen(argv[1], "r");
        if (f == NULL)
            return FILE_ERROR;
        int arr_len = 0;
        if (get_arr_len(&arr_len, f) != EXIT_SUCCESS)
        {
            fclose(f);
            return CONTENTS_ERROR;
        }    
        if (arr_len == 0)
        {
            fclose(f);
            return EMPTY_ARRAY_ERROR;
        }
        int *arr = malloc(sizeof(int) * arr_len);
        if (arr == NULL)
        {
            fclose(f);
            return MEMORY_ERROR;
        }
        if (fill_array(arr, arr + arr_len, f) == EXIT_FAILURE)
        {
            fclose(f);
            free(arr);     
            return CONTENTS_ERROR;
        }
        g = fopen(argv[2], "w");
        if (g == NULL)
        {
            fclose(f);
            free(arr);
            return FILE_ERROR;
        }
        if ((argc == 4) && (strcmp(argv[3], "f") == 0))
        {
            int *new_arr_pb = NULL;
            int *new_arr_pe = NULL;
            int rc = key(arr, arr + arr_len, &new_arr_pb, &new_arr_pe);
            if (rc != EXIT_SUCCESS)
            {
                fclose(f);
                fclose(g);
                free(arr);
                return rc;
            }
            mysort(new_arr_pb, new_arr_pe - new_arr_pb, sizeof(int), comparator_for_int);
            print_array(new_arr_pb, new_arr_pe, g);
            free(new_arr_pb);
        }
        else if (argc == 3)
        {
            mysort(arr, arr_len, sizeof(int), comparator_for_int);
            print_array(arr, arr + arr_len, g);
        }
        else
        {
            fclose(f);
            fclose(g);
            free(arr);
            return ARGS_ERROR;
        }
        fclose(f);
        fclose(g);
        free(arr);
        return EXIT_SUCCESS;
    }
    else
        return ARGS_ERROR;
}
