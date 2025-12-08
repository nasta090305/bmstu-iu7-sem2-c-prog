#ifndef PROCESS_H
#define PROCESS_H
#include <stdlib.h>
#include <stdio.h>

int max_and_min(FILE *f, double *max_of_f, double *min_of_f);
void process(FILE *f, int *res, double avg);

#endif
