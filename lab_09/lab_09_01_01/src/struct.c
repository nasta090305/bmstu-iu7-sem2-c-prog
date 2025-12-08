/**
 * @file struct.c
 * @author Aleksandrova Anastasiya
 * @brief Модуль, хранящий функции для работы со структурой movie_t. Описание в заголовочном файле
 * @version 1.0
 * @date 2023-10-29
 * 
 */
#include "struct.h"

int scan_array(movie_t **array, int *allocated, int *arr_len, FILE *f, char *field)
{
    movie_t *elem;
    size_t len;
    elem = malloc(sizeof(movie_t));
    if (! elem)
        return 1;
    while (! feof(f))
    {
        elem->name = NULL;
        elem->title = NULL;
        elem->year = 0;
        if (getline(&elem->title, &len, f) == -1)
        {
            free(elem->title);
            free(elem);
            return 1;
        }
        if (strlen(elem->title) == 0)
        {
            free(elem->title);
            free(elem);
            return 1;
        }
        elem->title[strlen(elem->title) - 1] = '\0';
        if (is_spaces(elem->title))
        {
            free(elem->title);
            free(elem);
            return 1;
        }
        // puts(elem->title);
        if (strlen(elem->title) == 0)
        {
            free(elem->title);
            free(elem);
            return 1;
        }
        if (getline(&elem->name, &len, f) == -1)
        {
            free(elem->name);
            free(elem->title);
            free(elem);
            return 1;
        }
        if (strlen(elem->name) == 0)
        {
            free(elem->title);
            free(elem->name);
            free(elem);
            return 1;
        }
        elem->name[strlen(elem->name) - 1] = '\0';
        if (strlen(elem->name) == 0)
        {
            free(elem->title);
            free(elem->name);
            free(elem);
            return 1;
        }
        if (is_spaces(elem->name))
        {
            free(elem->title);
            free(elem->name);
            free(elem);
            return 1;
        }
        // puts(elem->name);
        if (fscanf(f, "%d\n", &elem->year) != 1)
        {
            free(elem->name);
            free(elem->title);
            free(elem);
            return 1;
        }
        if (elem->year < 0)
        {
            free(elem->name);
            free(elem->title);
            free(elem);
            return 1;
        }
        // printf("%d\n", elem->year);
        (*arr_len)++;
        if (*arr_len > *allocated)
        {
            movie_t *temp = realloc(*array, (*allocated + 2) * sizeof(movie_t));
            if (! temp)
            {
                free(elem->name);
                free(elem->title);
                free(elem);
                return 1;
            }
            *array = temp;
            *allocated += 2;
        }
        int i = *arr_len - 1;
        (*array)[i].name = elem->name;
        (*array)[i].title = elem->title;
        (*array)[i].year = elem->year;
        if (strcmp(field, "title") == 0)
            while (i > 0 && strcmp(elem->title, ((*array)[i - 1]).title) < 0)
            {
                (*array)[i] = (*array)[i - 1];
                (*array)[i - 1].name = elem->name;
                (*array)[i - 1].title = elem->title;
                (*array)[i - 1].year = elem->year;
                i--;
            }
        if (strcmp(field, "name") == 0)
            while (i > 0 && strcmp(elem->name, ((*array)[i - 1]).name) < 0)
            {
                (*array)[i] = (*array)[i - 1];
                (*array)[i - 1].name = elem->name;
                (*array)[i - 1].title = elem->title;
                (*array)[i - 1].year = elem->year;
                i--;
            }
        if (strcmp(field, "year") == 0)
            while (i > 0 && (elem->year < ((*array)[i - 1]).year))
            {
                (*array)[i] = (*array)[i - 1];
                (*array)[i - 1].name = elem->name;
                (*array)[i - 1].title = elem->title;
                (*array)[i - 1].year = elem->year;
                i--;
            }
    }
    free(elem);
    return 0;
}

void print_array(movie_t *array, int arr_len)
{
    for (int i = 0; i < arr_len; i++)
        printf("%s\n%s\n%d\n", array[i].title, array[i].name, array[i].year);
}

int bin_search(movie_t *array, int arr_len, char *field, char *key)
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

void free_array(movie_t *array, int arr_len)
{
    for (int i = 0; i < arr_len; i++)
    {
        free(array[i].title);
        free(array[i].name);
    }
    free(array);
}

int is_spaces(char *str)
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] != ' ')
            return 0;
        i++;
    }
    return 1;
}