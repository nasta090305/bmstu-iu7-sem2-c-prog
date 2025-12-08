/**
 * @file struct.c
 * @author Aleksandrova Anastasiya
 * @brief Модуль, хранящий функции для работы со структурой movie_t. Описание в заголовочном файле
 * @version 1.0
 * @date 2023-09-10
 * 
 */
#include "struct.h"

int scan_array(movie_t array[], int *arr_len, FILE *f, char *field)
{
    movie_t elem;
    int n;
    while (! feof(f))
    {
        if (fgets(elem.title, TITLE_LEN, f) == NULL)
            return 1;
        n = strlen(elem.title);
        if (n == 0)
            return 1;
        if (elem.title[n - 1] == '\n')
            elem.title[n - 1] = '\0';
        else
            return 1;
        if (is_spaces(elem.title) || strlen(elem.title) == 0)
            return 1;
        if (fgets(elem.name, NAME_LEN, f) == NULL)
            return 1;
        n = strlen(elem.name);
        if (n == 0)
            return 1;
        if (elem.name[n - 1] == '\n')
            elem.name[n - 1] = '\0';
        else
            return 1;
        if (is_spaces(elem.name) || strlen(elem.name) == 0)
            return 1;
        if (fscanf(f, "%d\n", &elem.year) != 1)
            return 1;
        if (elem.year < 1895 || elem.year > 2023)
            return 1;
        (*arr_len)++;
        if (*arr_len > FILE_LEN)
            return 1;
        int i = *arr_len - 1;
        array[i] = elem;
        if (strcmp(field, "title") == 0)
            while (strcmp(elem.title, array[i - 1].title) < 0 && i > 0)
            {
                array[i] = array[i - 1];
                array[i - 1] = elem;
                i--;
            }
        if (strcmp(field, "name") == 0)
            while (strcmp(elem.name, array[i - 1].name) < 0 && i > 0)
            {
                array[i] = array[i - 1];
                array[i - 1] = elem;
                i--;
            }
        if (strcmp(field, "year") == 0)
            while (elem.year < array[i - 1].year && i > 0)
            {
                array[i] = array[i - 1];
                array[i - 1] = elem;
                i--;
            }
    }
    return 0;
}

void print_array(movie_t array[], int arr_len)
{
    for (int i = 0; i < arr_len; i++)
        printf("%s\n%s\n%d\n", array[i].title, array[i].name, array[i].year);
}

int bin_search(movie_t array[], int arr_len, char *field, char *key)
{
    int high, middle, low;
    high = arr_len - 1;
    low = 0;
    while (low <= high)
    {
        middle = (high + low) / 2;
        if (strcmp(field, "title") == 0)
        {
            if (strcmp(key, array[middle].title) < 0)
                high = middle - 1;
            else if (strcmp(key, array[middle].title) > 0)
                low = middle + 1;
            else
                return middle;
        }
        if (strcmp(field, "name") == 0)
        {
            if (strcmp(key, array[middle].name) < 0)
                high = middle - 1;
            else if (strcmp(key, array[middle].name) > 0)
                low = middle + 1;
            else
                return middle;
        }
        if (strcmp(field, "year") == 0)
        {
            if (atoi(key) < array[middle].year)
                high = middle - 1;
            else if (atoi(key) > array[middle].year)
                low = middle + 1;
            else
                return middle;
        }
    }
    return -1;
}


int is_spaces(char *str)
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] != ' ')
            return 0;
    }
    return 1;
}