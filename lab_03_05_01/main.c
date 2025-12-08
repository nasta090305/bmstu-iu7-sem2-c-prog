#include <stdio.h>
#include <math.h>
#include "matrix.h"
#define MAXARRAYLEN 1024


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
    int k[MAXARRAYLEN];
    size_t lenk = 0;
    form_an_array(k, &lenk, matr, n, m);
    if (lenk == 0)
    {
        printf("Нет чисел с суммой цифр больше десяти\n");
        return 2;
    }
    move_three(k, lenk);
    fill_matrix_from_array(matr, n, m, k);
    printf("Полученная матрица:\n");
    print_matrix(matr, n, m);
}
