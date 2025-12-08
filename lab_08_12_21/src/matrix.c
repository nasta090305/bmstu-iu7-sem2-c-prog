/**
 * @file matrix.c
 * @author Александрова Анастасия
 * @brief Модуль, содержащий функции для работы с матрицами
 * @version 0.1
 * @date 2023-10-22
 * 
 * @copyright Copyright (c) 2023
 * 
 */
#include "matrix.h"

void print_matrix(matrix_t *matrix, FILE *f)
{
    fprintf(f, "%d %d\n", matrix->n, matrix->m);
    for (int i = 0; i < matrix->n; i++)
    {
        for (int j = 0; j < matrix->m; j++)
            fprintf(f, "%.6lf ", matrix->data[i][j]);
        fprintf(f, "\n");
    }
}

int scan_matrix(matrix_t *matrix, FILE *f)
{
    if (fscanf(f, "%d", &matrix->n) != 1 || matrix->n <= 0)
        return MATRIX_LEN_ERR;
    if (fscanf(f, "%d", &matrix->m) != 1 || matrix->m <= 0)
        return MATRIX_LEN_ERR;
    matrix->data = allocate_matrix(matrix->n, matrix->m);
    if (!matrix->data)
        return MEMORY_ERR;
    int len;
    if (fscanf(f, "%d", &len) != 1 || len < 0)
    {
        free_matrix(matrix);
        return MATRIX_LEN_ERR;
    }
    int row, col;
    for (int i = 0; i < len; i++)
    {
        if (fscanf(f, "%d", &row) != 1 || row <= 0 || row > matrix->n)
        {
            free_matrix(matrix);
            return MATRIX_ID_ERR;
        }
        if (fscanf(f, "%d", &col) != 1 || col <= 0 || col > matrix->m)
        {
            free_matrix(matrix);
            return MATRIX_ID_ERR;
        }
        if (fscanf(f, "%lf", &matrix->data[row - 1][col - 1]) != 1 || fabs(matrix->data[row - 1][col - 1]) < EPS)
        {
            free_matrix(matrix);
            return MATRIX_CONTENTS_ERR;
        }
    }
    return 0;
}

double **allocate_matrix(int n, int m)
{
    double **matrix;
    matrix = malloc(sizeof(double*) * n);
    if (matrix == NULL)
        return NULL;
    for (int i = 0; i < n; i++)
    {
        matrix[i] = calloc(m, sizeof(double));
        if (matrix[i] == NULL)
        {
            for (int j = 0; j < i; j++)
                free(matrix[j]);
            free(matrix);
            return NULL;
        }    
    }
    return matrix;
}

void sum_matrix(matrix_t *a, matrix_t *b, matrix_t *c)
{
    for (int i = 0; i < c->n; i++)
        for (int j = 0; j < c->m; j++)
            c->data[i][j] = a->data[i][j] + b->data[i][j];
}

void mul_matrix(matrix_t *a, matrix_t *b, matrix_t *c)
{
    for (int i = 0; i < a->n; i++)
        for (int j = 0; j < b->m; j++)
        {
            c->data[i][j] = 0;
            for (int k = 0; k < a->m; k++)
                c->data[i][j] += a->data[i][k] * b->data[k][j];
        }
}

void free_matrix(matrix_t *matrix)
{
    for (int i = 0; i < matrix->n; i++)
        free(matrix->data[i]);
    free(matrix->data);
}

int determinant(matrix_t *matrix, double *res)
{
    *res = 0;
    if (matrix->n == 1)
    {
        *res = matrix->data[0][0];
        return EXIT_SUCCESS;
    }
    if (matrix->n == 2)
    {
        *res = matrix->data[0][0] * matrix->data[1][1] - matrix->data[0][1] * matrix->data[1][0];
        return EXIT_SUCCESS;
    }
    matrix_t minor;
    minor.n = matrix->n - 1;
    minor.m = matrix->n - 1;
    minor.data = allocate_matrix(minor.n, minor.m);
    if (!minor.data)
        return MEMORY_ERR;
    for (int elem = 0; elem < matrix->n; elem++)
    {
        for (int i = 1; i < matrix->n; i++)
        {
            for (int j = 0, j_min = 0; j < matrix->m; j++)
                if (j != elem)
                {
                    minor.data[i - 1][j_min] = matrix->data[i][j];
                    j_min++;
                }
        }
        double det = 0;
        determinant(&minor, &det);
        if (elem % 2 == 0)
            *res += matrix->data[0][elem] * det;
        else
            *res -= matrix->data[0][elem] * det;
    }
    free_matrix(&minor);
    return 0;
}

void mtrcpy(double arr[][10], matrix_t *matrix)
{
    for (int i = 0; i < matrix->n; i++)
        for (int j = 0; j < matrix->m; j++)
            matrix->data[i][j] = arr[i][j];
}

int mtrcmp(matrix_t *matrix1, matrix_t *matrix2)
{
    if (matrix1->n != matrix2->n || matrix1->m != matrix2->m)
        return 1;
    for (int i = 0; i < matrix1->n; i++)
        for (int j = 0; j < matrix1->m; j++)
            if (fabs(matrix1->data[i][j] - matrix2->data[i][j]) > EPS)
                return 1;
    return 0;
}
