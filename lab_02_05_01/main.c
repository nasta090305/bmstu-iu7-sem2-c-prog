#include <stdio.h>
#include <stdlib.h>

#define INPUT_ERROR 1
#define ARRAY_LENGTH_ERROR 2
#define NO_POS_OR_NEG_ERROR 3
#define NMAX 1024
#define N 10

int input_array(int *pfirst, int *plast)
{
    while (pfirst != plast)
        if (scanf("%d", pfirst) == 1)
            pfirst++;
        else
            return 1;
    return 0;
}

int *get_next_x(int *pfirst, int *plast)
{
    while (pfirst != plast)
        if (*pfirst >= 0)
            pfirst++;
        else
            return pfirst;
    return NULL;
}

int *get_next_y(int *pfirst, int *plast)
{
    while (plast != pfirst - 1)
        if (*plast <= 0)
            plast--;
        else
            return plast;
    return NULL;
}

int get_result(int *pfirst, int *plast)
{
    int res = 0;
    int *cur_x = pfirst;
    int *cur_y = plast;
    cur_x = get_next_x(cur_x, plast);
    cur_y = get_next_y(pfirst, cur_y - 1);
    while (cur_x && cur_y)
    {
        res += *cur_x * *cur_y;
        cur_x = get_next_x(cur_x + 1, plast);
        cur_y = get_next_y(pfirst, cur_y - 1);
    }
    return res;
}

int main(void)
{
    int first[NMAX];
    size_t n;
    int *pfirst = first;
    printf("Введите количество чисел в массиве:\n");
    if (scanf("%zu", &n) != 1)
    {
        printf("Необходим ввод числа\n");
        return INPUT_ERROR;
    }
    if (n > N || n <= 0)
    {
        printf("Некорректное количество элементов в массиве, ожидалось от нуля до десяти\n");
        return ARRAY_LENGTH_ERROR;
    }
    printf("Введите элементы массива:\n");
    if (input_array(pfirst, pfirst + n) == 1)
    {
        printf("Необходим ввод числа\n");
        return INPUT_ERROR;
    }
    int res = get_result(pfirst, pfirst + n);
    if (res == 0)
    {
        printf("Нет отрицательных или положительных чисел.\n");
        return NO_POS_OR_NEG_ERROR;
    }
    else
    {
        printf("Полученный результат: %d", res);
        return 0;
    }
}
