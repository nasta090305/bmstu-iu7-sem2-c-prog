#include <stdio.h>
#include "matrix.h"


int main(void)
{
    mymatrix matr;
    size_t n, m;
    printf("Введите количество строк в матрице:\n");
    if (scanf("%zu", &n) != 1 || n > N || n == 0)
    {
        printf("Некорректный ввод.\n");
        return 1;
    }
    printf("Введите количество столбцов в матрице:\n");
    if (scanf("%zu", &m) != 1 || m > N || m == 0)
    {
        printf("Некорректный ввод.\n");
        return 1;
    }
    if (scan_matrix(matr, n, m) == 1)
    {
        printf("Некорректный ввод.\n");
        return 1;
    }
    printf("Полученная матрица:\n");
    bubble_sort(matr, n, m);
    print_matrix(matr, n, m);
}
