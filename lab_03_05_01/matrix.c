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

void form_an_array(int k[], size_t *p_lenk, mymatrix matr, size_t n, size_t m)
{
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            if (sum_of_digits(matr[i][j]) > 10)
            {
                k[*p_lenk] = matr[i][j];
                (*p_lenk)++;
            }
}

void move_three(int k[], size_t lenk)
{
    if (lenk > 3)
    {
        int temp[3];
        for (size_t i = 0; i < 3; i++)
            temp[i] = k[i];
        for (size_t i = 0; i < lenk - 3; i++)
            k[i] = k[i + 3];
        k[lenk - 1] = temp[2];
        k[lenk - 2] = temp[1];
        k[lenk - 3] = temp[0];
    }
    if (lenk == 2)
    {
        int temp = k[0];
        k[0] = k[1];
        k[1] = temp;
    }
}

void fill_matrix_from_array(mymatrix matr, size_t n, size_t m, int k[])
{
    int count = 0;
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            if (sum_of_digits(matr[i][j]) > 10)
                matr[i][j] = k[count++];
}
