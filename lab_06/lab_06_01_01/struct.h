#ifndef STRUCT_H
#define STRUCT_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define TITLE_LEN 26
#define NAME_LEN 26
#define FILE_LEN 15
#define INT_MAX_LEN 4

/**
* @brief Структура, хранящая в себе фильм, 
* с тремя свойствами - названием, именем режиссера и годом выхода
*
*/
typedef struct
{
    char title[TITLE_LEN]; // Название фильма до 25 символов
    char name[NAME_LEN]; // Название имени до 25 символов
    int year; // Год
} movie_t;

/**
 * @brief Чтение массива структур из файла с сортировкой по указанному полю
 * Проверка корректности входных данных осуществляется программой
 * 
 * @param array Массив структур фильмов
 * @param arr_len Указатель на длину массива
 * @param f Файловая переменная
 * @param field Поле, по которому производится сортировка
 * 
 * @return 0 при корректной работе, 1 при ошибке
 */
int scan_array(movie_t array[], int *arr_len, FILE *f, char *field);

/**
 * @brief Вывод массива структур на экран
 * 
 * @param array Массив структур
 * @param arr_len Длина массива
 */
void print_array(movie_t array[], int arr_len);

/**
 * @brief Бинарный поиск в массиве по заданному полю структуры
 * 
 * @param array Отсортированный массив структур
 * @param arr_len Длина массива структур
 * @param field Поле, по которому производится поиск
 * @param key Ключ, по которому производится поиск
 * @return 0 при корректной работе, 1 при ошибке
 */
int bin_search(movie_t array[], int arr_len, char *field, char *key);

/**
* @brief Проверка состоит ли строка только из пробелов
*
* @param str Строка
* @return 0, если есть символы кроме пробелов, 1 в противном случае
*/
int is_spaces(char *str);
#endif
