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

void myswap(mymatrix matr, size_t n)
{
    for (size_t i = 0; i <= (n / 2); i++)
        for (size_t j = i; j < n - i; j++)
        {
            int temp = matr[i][j];
            matr[i][j] = matr[n - 1 - i][j];
            matr[n - 1 - i][j] = temp;
        }
}
