/**
 * @file main.c
 * @author Александрова Анастасия
 * @brief Основная функция
 * @version 0.1
 * @date 2023-10-22
 * 
 * @copyright Copyright (c) 2023
 * 
 */
#include "matrix.h"

int main(int argc, char **argv)
{
    FILE *f;
    int rc;
    if (argc == 5)
    {
        matrix_t matrix1, matrix2, res;
        f = fopen(argv[2], "r");
        if (!f)
            return FILE_ERR;
        if ((rc = scan_matrix(&matrix1, f)) != 0)
        {
            fclose(f);
            return rc;
        }
        fclose(f);
        f = fopen(argv[3], "r");
        if (!f)
        {
            free_matrix(&matrix1);
            return FILE_ERR;
        }
        if ((rc = scan_matrix(&matrix2, f)) != 0)
        {
            fclose(f);
            free_matrix(&matrix1);
            return rc;
        }
        fclose(f);
        if (strcmp(argv[1], "a") == 0)
        {
            if (matrix1.n != matrix2.n || matrix1.m != matrix2.m)
            {
                free_matrix(&matrix1);
                free_matrix(&matrix2);
                return SUM_ERR;
            }
            res.n = matrix1.n;
            res.m = matrix1.m;
            res.data = allocate_matrix(res.n, res.m);
            if (!res.data)
            {
                free_matrix(&matrix1);
                free_matrix(&matrix2);
                return MEMORY_ERR;                
            }
            sum_matrix(&matrix1, &matrix2, &res);
        }
        else if (strcmp(argv[1], "m") == 0)
        {
            if (matrix1.m != matrix2.n)
            {
                free_matrix(&matrix1);
                free_matrix(&matrix2);
                return MUL_ERR;
            }
            res.n = matrix1.n;
            res.m = matrix2.m;
            res.data = allocate_matrix(res.n, res.m);
            if (!res.data)
            {
                free_matrix(&matrix1);
                free_matrix(&matrix2);
                return MEMORY_ERR;                
            }
            mul_matrix(&matrix1, &matrix2, &res);
        }
        else
            return ARGS_ERR;
        f = fopen(argv[4], "w");
        if (!f)
        {
            free_matrix(&matrix1);
            free_matrix(&matrix2);
            free_matrix(&res);
            return FILE_ERR;
        }
        print_matrix(&res, f);
        fclose(f);
        free_matrix(&matrix1);
        free_matrix(&matrix2);
        free_matrix(&res);
    }
    else if (argc == 4 && strcmp(argv[1], "o") == 0)
    {
        matrix_t matrix;
        double det = 0;
        f = fopen(argv[2], "r");
        if (!f)
            return FILE_ERR;
        if ((rc = scan_matrix(&matrix, f)) != 0)
        {
            fclose(f);
            return rc;
        }
        fclose(f);
        if (matrix.n != matrix.m)
        {
            free_matrix(&matrix);
            return DET_ERR;
        }
        if ((rc = determinant(&matrix, &det)) != 0)
        {
            free_matrix(&matrix);
            return rc;
        }
        f = fopen(argv[3], "w");
        if (!f)
        {
            free_matrix(&matrix);
            return FILE_ERR;
        }
        fprintf(f, "%.6lf", det);
        fclose(f);
        free_matrix(&matrix);
    }
    else
        return ARGS_ERR;
    return 0;
}