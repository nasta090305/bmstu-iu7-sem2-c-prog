#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define STR_NMAX 257
#define WORD_NMAX 17

int get_array_of_words(char arr[][WORD_NMAX], size_t *parrlen, char *str);
void process_word(char *res, char *word);
void get_new_string(char *res, char arr[][WORD_NMAX], size_t *parrlen);
#endif
