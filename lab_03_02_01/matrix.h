#ifndef MATRIX_H
#define MATRIX_H
#include <stdlib.h>
#define NMAX 32
#define N 10
typedef int mymatrix[NMAX][NMAX];

int scan_matrix(mymatrix matr, size_t n, size_t m);
void print_matrix(mymatrix matr, size_t n, size_t m);
void get_result_array(int k[], mymatrix matr, size_t n, size_t m);
void index_min(size_t *pimin, size_t *pjmin, mymatrix matr, size_t n, size_t m);
void delete_row(mymatrix matr, size_t *pn, size_t m, size_t k);
void delete_column(mymatrix matr, size_t n, size_t *pm, size_t k);
int sum_of_digits(int n);
#endif
