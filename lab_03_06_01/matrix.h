#ifndef MATRIX_H
#define MATRIX_H
#include <stdlib.h>
#define NMAX 32
#define N 10
typedef int mymatrix[NMAX][NMAX];

void fill_matrix(mymatrix matr, size_t n);
void print_matrix(mymatrix matr, size_t n);
#endif
