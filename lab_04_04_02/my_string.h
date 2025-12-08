#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#define STR_NMAX 257
#define WORD_NMAX 17

int get_array_of_words(char arr[][WORD_NMAX], size_t *parrlen, char *str);
int is_in_arr(char arr[][WORD_NMAX], size_t arrlen, char *str);
int is_month_correct(char *month);
int is_date_correct(char arr[][WORD_NMAX]);
int is_leap_year(int year);
#endif
