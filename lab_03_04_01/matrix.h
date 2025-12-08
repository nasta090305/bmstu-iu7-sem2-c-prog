#ifndef MATRIX_H
#define MATRIX_H
#include <stdlib.h>
#define NMAX 32
#define N 10
typedef int mymatrix[NMAX][NMAX];

int scan_matrix(mymatrix matr, size_t n, size_t m);
void print_matrix(mymatrix matr, size_t n, size_t m);
void myswap(mymatrix matr, size_t n);
#endif
