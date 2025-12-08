#include "process.h"
#define NOT_ENOUGH_DATA_ERROR -1

int process(FILE *f, int *first_max, int *second_max)
{
    int elem;
    int count = 0;
    while (fscanf(f, "%d", &elem) == 1)
    {
        count++;
        if (elem >= *first_max)
        {
            *second_max = *first_max;
            *first_max = elem;
        }
        else if (elem > *second_max)
            *second_max = elem;
    }
    if (count < 2)
        return NOT_ENOUGH_DATA_ERROR;
    return EXIT_SUCCESS;
}
