#ifndef MATRIX_H
#define MATRIX_H
#include <stdlib.h>
#define NMAX 32
#define N 10
typedef int mymatrix[NMAX][NMAX];

int scan_matrix(mymatrix matr, size_t n, size_t m);
void print_matrix(mymatrix matr, size_t n, size_t m);
void form_an_array(int k[], size_t *p_lenk, mymatrix matr, size_t n, size_t m);
void fill_matrix_from_array(mymatrix matr, size_t n, size_t m, int k[]);
void move_three(int k[], size_t lenk);
#endif
