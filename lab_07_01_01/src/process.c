/**
 * @file process.c
 * @author Aleksandrova Anastasiya
 * @brief Модуль, хранящий функции для обработки массива чисел. Описание в заголовочном файле
 * @version 0.1
 * @date 2023-10-01
 * 
 */
#include "process.h"

int get_arr_len(int *arr_len, FILE *f)
{
    int buf;
    fseek(f, 0, SEEK_SET);
    while (fscanf(f, "%d", &buf) == 1)
        (*arr_len)++;
    if (feof(f))
        return EXIT_SUCCESS;
    else
        return EXIT_FAILURE;
}

int fill_array(int *pb, int *pe, FILE *f)
{
    fseek(f, 0, SEEK_SET);
    for (int *pcur = pb; pcur < pe; pcur++)
    {
        if (fscanf(f, "%d", pcur) != 1)
            return EXIT_FAILURE;
    }
    if (! feof(f))
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int key(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst)
{
    if (pb_src == NULL || pe_src == NULL || pb_src >= pe_src)
        return EXIT_FAILURE;
    int new_arr_len = 0;
    int id_min = 0;
    int id_max = 0;
    get_new_arr_len(&new_arr_len, &id_min, &id_max, pb_src, pe_src);
    if (new_arr_len == 0)
        return EMPTY_ARRAY_ERROR;
    *pb_dst = malloc(sizeof(int) * new_arr_len);
    if (*pb_dst == NULL)
        return MEMORY_ERROR;
    if (id_max < id_min)
        swap(&id_max, &id_min, sizeof(int));
    *pe_dst = *pb_dst + new_arr_len;
    for (int i = id_min + 1; i < id_max; i++)
        *(*pb_dst + i - (id_min + 1)) = *(pb_src + i); 
    return EXIT_SUCCESS;
}

void get_new_arr_len(int *new_arr_len, int *id_min, int *id_max, const int *pb, const int *pe)
{
    for (const int *pcur = pb; pcur < pe; pcur++)
    {
        if (*pcur < *(pb + *id_min))
            *id_min = pcur - pb;
        if (*pcur > *(pb + *id_max))
            *id_max = pcur - pb;
    }
    *new_arr_len = labs(*id_max - *id_min) - 1;
    if (*id_max == *id_min)
        *new_arr_len = 0;
}

void print_array(int *pb, int *pe, FILE *f)
{
    for (int *pcur = pb; pcur < pe; pcur++)
        fprintf(f, "%d ", *pcur);
}

int comparator_for_int(const void *a, const void *b)
{
    const int *a_int = a;
    const int *b_int = b;
    return *a_int - *b_int;
}

void swap(void *a, void *b, size_t size)
{
    char temp;
    char *pa = a;
    char *pb = b;
    for (size_t i = 0; i < size; i++, pa++, pb++)
    {
        temp = *pa;
        *pa = *pb;
        *pb = temp;
    }
}

void mysort(void *ptr, size_t count, size_t size, int (*comp)(const void *, const void *))
{
    char *pbeg = ptr;
    char *pend = pbeg + count * size;
    char *pmax;
    for (char *plast = pend - size; plast > pbeg; plast -= size)
    {
        pmax = pbeg;
        for (char *pcur = pbeg; pcur <= plast; pcur += size)
        {
            if (comp(pmax, pcur) < 0)
                pmax = pcur;   
        }
        swap(plast, pmax, size);
    }
}