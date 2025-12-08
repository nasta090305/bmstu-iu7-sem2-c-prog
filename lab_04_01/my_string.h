#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *my_strpbrk(const char *str, const char *sym);
size_t my_strspn(const char *str, const char *sym);
size_t my_strcspn(const char *str, const char *sym);
char *my_strchr(const char *str, int sym);
char *my_strrchr(const char *str, int sym);
#endif
