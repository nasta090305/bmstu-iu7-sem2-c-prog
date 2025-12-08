#ifndef MATRIX_H
#define MATRIX_H
#include <stdlib.h>
#define NMAX 32
#define N 10
typedef int mymatrix[NMAX][NMAX];

int scan_matrix(mymatrix matr, size_t n, size_t m);
void print_matrix(mymatrix matr, size_t n, size_t m);
int max_of_row(int row[], size_t m);
void swap_with_next_row(mymatrix matr, size_t m, size_t k);
void bubble_sort(mymatrix matr, size_t n, size_t m);
#endif
