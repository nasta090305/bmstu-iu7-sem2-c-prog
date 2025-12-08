#ifndef MATRIX_H
#define MATRIX_H
#include <stdlib.h>
#define NMAX 32
#define N 10
typedef int mymatrix[NMAX][NMAX];

int scan_matrix(mymatrix matrix, size_t n, size_t m);
int is_descending(mymatrix matr, size_t n, size_t j);
void get_result_array(int k[], mymatrix matr, size_t n, size_t m);
#endif
