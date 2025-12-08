#include <stdio.h>
#include "matrix.h"

int scan_matrix(mymatrix matr, size_t n, size_t m)
{
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            if (scanf("%d", &matr[i][j]) != 1)
                return 1;
    return 0;
}

void print_matrix(mymatrix matr, size_t n, size_t m)
{
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < m; j++)
            printf("%d ", matr[i][j]);
        printf("\n");
    }
}

int max_of_row(int row[], size_t m)
{
    int res = row[0];
    for (size_t i = 1; i < m; i++)
        if (row[i] > res)
            res = row[i];
    return res;
}

void swap_with_next_row(mymatrix matr, size_t m, size_t k)
{
    int temp = 0;
    for (size_t i = 0; i < m; i++)
    {
        temp = matr[k][i];
        matr[k][i] = matr[k + 1][i];
        matr[k + 1][i] = temp;
    }
}

void bubble_sort(mymatrix matr, size_t n, size_t m)
{
    for (size_t i = 0; i < n - 1; i++)
    {
        for (size_t j = 0; j < n - i - 1; j++)
            if (max_of_row(matr[j], m) < max_of_row(matr[j + 1], m))
                swap_with_next_row(matr, m, j);
    }
}
