#include <stdio.h>
#include <math.h>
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

int sum_of_digits(int n)
{
    n = abs(n);
    int res = 0;
    while (n > 0)
    {
        res += (n % 10);
        n /= 10;
    }
    return res;
}

void index_min(size_t *pimin, size_t *pjmin, mymatrix matr, size_t n, size_t m)
{
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            if (sum_of_digits(matr[*pimin][*pjmin]) > sum_of_digits(matr[i][j]))
            {
                *pimin = i;
                *pjmin = j;
            }
}

void delete_row(mymatrix matr, size_t *pn, size_t m, size_t k)
{
    for (size_t i = k; i < *pn; i++)
        for (size_t j = 0; j < m; j++)
            matr[i][j] = matr[i + 1][j];
    (*pn)--;
}


void delete_column(mymatrix matr, size_t n, size_t *pm, size_t k)
{
    for (size_t i = 0; i < n; i++)
        for (size_t j = k; j < *pm; j++)
            matr[i][j] = matr[i][j + 1];
    (*pm)--;
}
