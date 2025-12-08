#include "process.h"

int max_and_min(FILE *f, double *max_of_f, double *min_of_f)
{
    double num;
    int count = 0;
    while (fscanf(f, "%lf", &num) == 1)
    {
        count++;
        if (num > *max_of_f)
            *max_of_f = num;
        if (num < *min_of_f)
            *min_of_f = num;
    }
    if (count == 0)
        return 2;
    if (! feof(f))
        return 1;
    return 0;
}

void process(FILE *f, int *res, double avg)
{
    double num;
    while (fscanf(f, "%lf", &num) == 1)
        if (num > avg)
            (*res)++;
}
