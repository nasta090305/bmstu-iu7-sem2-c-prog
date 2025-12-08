#include <stdio.h>
#include <math.h>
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
    size_t imin = 0;
    size_t jmin = 0;
    index_min(&imin, &jmin, matr, n, m);
    delete_row(matr, &n, m, imin);
    if (n == 0)
    {
        printf("Пустая матрица\n");
        return 2;
    }
    delete_column(matr, n, &m, jmin);
    if (m == 0)
    {
        printf("Пустая матрица\n");
        return 2;
    }
    else
    {
        printf("Полученная матрица:\n");
        print_matrix(matr, n, m);
    }
}
