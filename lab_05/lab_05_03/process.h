#ifndef PROCESS_H
#define PROCESS_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void from_txt_to_bin(FILE *f, char *name);
void create_file(FILE *f);
int print_file(FILE *f);
int amount_of_numbers(FILE *f);
void put_number_by_pos(FILE *f, int id, int num);
int get_number_by_pos(int *num, FILE *f, int id);
int bubble_sort(FILE *f);
#endif
