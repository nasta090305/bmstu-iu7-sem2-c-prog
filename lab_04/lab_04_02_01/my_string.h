#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define STR_NMAX 257
#define WORD_NMAX 17
#define WORD_LENGHT_ERROR 1
#define STRING_LENGHT_ERROR 2
#define EMPTY_STRING_ERROR 3

int get_array_of_words(char arr[][WORD_NMAX], size_t *parrlen, char *str);
int is_in_arr(char arr[][WORD_NMAX], size_t arrlen, char *str);
void sort_str(char arr[][WORD_NMAX], size_t arrlen);
#endif
