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


int is_descending(mymatrix matr, size_t n, size_t j)
{
    if (n == 1)
        return 0;
    for (size_t i = 1; i < n; i++)
        if (matr[i][j] >= matr[i - 1][j])
            return 0;
    return 1;
}


void get_result_array(int k[], mymatrix matr, size_t n, size_t m)
{
    for (size_t i = 0; i < m; i++)
        k[i] = is_descending(matr, n, i);
}
