#ifndef PROCESS_H
#define PROCESS_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define ARGS_ERROR 1
#define FILE_ERROR 2
#define MEMORY_ERROR 3
#define EMPTY_ARRAY_ERROR 4
#define CONTENTS_ERROR 5

/**
 * @brief Получает длину массива чисел из файла
 * 
 * @param arr_len Переменная, куда будет записана длина
 * @param f Файл
 * @return int Код ошибки
 */
int get_arr_len(int *arr_len, FILE *f);

/**
 * @brief Заполняет динамический массив числами из файла
 * 
 * @param pb Указатель на начало массива
 * @param pe Указатель на конец массива
 * @param f Файл
 * @return int Код ошибки
 */
int fill_array(int *pb, int *pe, FILE *f);

/**
 * @brief Функция-фильтр, которая находит в массиве элементы, находящиеся между максимальным и минимальным
 * 
 * @param pb_src Указатель на начало исходного массива
 * @param pe_src Указатель на конец исходного массива
 * @param pb_dst Указатель на переменную, в которую будет записан указатель на начало полученного массива
 * @param pe_dst Указатель на переменную, в которую будет записан указатель на конец полученного массива
 * @return int Код ошибки
 */
int key(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst);

/**
 * @brief Получает длину массива после фильтрации
 * 
 * @param new_arr_len Указатель на переменную, куда будет записана длина
 * @param id_min Указатель на минимальный элемент
 * @param id_max Указатель на максимальных элемент
 * @param pb Указатель на начало массива
 * @param pe Указатель на конец массива
 */
void get_new_arr_len(int *new_arr_len, int *id_min, int *id_max, const int *pb, const int *pe);

/**
 * @brief Записывает массив в файл
 * 
 * @param pb Указатель на начало массива
 * @param pe Указатель на конец массива
 * @param f Файл
 */
void print_array(int *pb, int *pe, FILE *f);

/**
 * @brief Сравнивает два числа типа int
 * 
 * @param a Указатель на первое число
 * @param b Указатель на второе число
 * @return int Результат сравнения
 */
int comparator_for_int(const void *a, const void *b);

/**
 * @brief Универсальная сортировка выбором
 * 
 * @param ptr Указатель на начало массива
 * @param count Количество элементов в массиве
 * @param size Размер одного элемента
 * @param comp Функция-компаратор для двух элементов
 */
void mysort(void *ptr, size_t count, size_t size, int (*comp)(const void *, const void *));

/**
 * @brief Функция, меняющая местами два элемента в массиве
 * 
 * @param a Указатель на первый элемент
 * @param b Указатель на второй элемент
 * @param size Размер элемента
 */
void swap(void *a, void *b, size_t size);

#endif