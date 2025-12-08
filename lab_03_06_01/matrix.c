#include <stdio.h>
#include "matrix.h"

void fill_matrix(mymatrix matr, size_t n)
{
    int el = 1;
    for (size_t i = 0; i < n / 2; i++)
    {
        for (size_t j = 0; j < n - 2 * i - 1; j++)
            matr[i][j + i] = el++;
        for (size_t j = 0; j < n - 2 * i - 1; j++)
            matr[j + i][n - i - 1] = el++;
        for (size_t j = n - 2 * i - 1; j > 0; j--)
            matr[n - i - 1][j + i] = el++;
        for (size_t j = n - 2 * i - 1; j > 0; j--)
            matr[j + i][i] = el++;
    }
    if (n % 2 == 1)
        matr[n / 2][n / 2] = el;
}

void print_matrix(mymatrix matr, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < n; j++)
            printf("%d ", matr[i][j]);
        printf("\n");
    }
}
