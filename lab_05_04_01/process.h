#ifndef PROCESS_H
#define PROCESS_H
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <unistd.h>
#define SURNAME_MAX 26
#define NAME_MAX 11
typedef struct
{
    char surname[SURNAME_MAX];
    char name[NAME_MAX];
    uint32_t marks[4];
} student_t;

int print_file(FILE *f);
int amount_of_students(FILE *f);
void from_txt_to_bin(FILE *f, char *name);
void from_bin_to_txt(FILE *f, char *name);
int get_by_pos(student_t *student, FILE *f, int id);
int put_by_pos(FILE *f, int id, student_t student);
int find_by_substring(FILE *output_file, FILE *input_file, char *substr);
double average_mark(FILE *f);
void delete_py_pos(FILE *f, int id);
int delete_less_than_average(FILE *f);
int bubble_sort(FILE *f);
#endif
