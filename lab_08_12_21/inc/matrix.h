#ifndef MATRIX_H
#define MATRIX_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define EPS 1e-8
#define MATRIX_LEN_ERR 1
#define MATRIX_CONTENTS_ERR 2
#define MATRIX_ID_ERR 3
#define FILE_ERR 4
#define MEMORY_ERR 5
#define SUM_ERR 6
#define MUL_ERR 7
#define ARGS_ERR 8
#define DET_ERR 9

/**
 * @brief Структура, хранящая информацию о динамической матрице вещественных чисел
 * 
 */
typedef struct 
{
    int n, m;
    double **data;
} matrix_t;

/**
 * @brief Функция, выделяющая память под динамическую матрицу
 * 
 * @param n Количество строк
 * @param m Количество столбцов
 * @return double** Указатель на выделенную память
 */
double **allocate_matrix(int n, int m);

/**
 * @brief Складывает матрицы
 * 
 * @param a Первое слагаемое
 * @param b Второе слагаемое
 * @param c Результат
 */
void sum_matrix(matrix_t *a, matrix_t *b, matrix_t *c);

/**
 * @brief Выводит матрицу в файл в простом формате
 * 
 * @param matrix Матрица
 * @param f Файл
 */
void print_matrix(matrix_t *matrix, FILE *f);

/**
 * @brief Освобождает динамическую матрицу
 * 
 * @param matrix Матрица
 */
void free_matrix(matrix_t *matrix);

/**
 * @brief Умножение матриц
 * 
 * @param a Первый множитель
 * @param b Второй множитель
 * @param c Результат
 */
void mul_matrix(matrix_t *a, matrix_t *b, matrix_t *c);

/**
 * @brief Считывает матрицу из файла в координатном виде
 * 
 * @param matrix Матрица
 * @param f Файл
 * @return int Код ошибки
 */
int scan_matrix(matrix_t *matrix, FILE *f);

/**
 * @brief Высчитывает определитель матрицы
 * 
 * @param matrix Матрица
 * @param res Переменная, в которую записывается определитель
 * @return int Код ошибки
 */
int determinant(matrix_t *matrix, double *res);

/**
 * @brief Сравнивает две матрицы
 * 
 * @param matrix1 Первая матрица
 * @param matrix2 Вторая матрица
 * @return int 0, если они равны и 1, если нет
 */
int mtrcmp(matrix_t *matrix1, matrix_t *matrix2);

/**
 * @brief Копирует содержимое статической матрицы в динамическую
 * 
 * @param arr Статическая матрица
 * @param matrix Динамическая матрица
 */
void mtrcpy(double arr[][10], matrix_t *matrix);

#endif
