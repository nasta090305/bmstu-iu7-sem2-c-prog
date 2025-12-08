#include "process.h"
#include <float.h>

int main(int argc, char **argv)
{
    FILE *f;
    if (argc != 2)
    {
        printf("Неправильное число аргументов\n");
        return 1;
    }
    f = fopen(argv[1], "r");
    if (f == NULL)
    {
        printf("Невозможно открыть файл");
        return 2;
    }
    double max_of_f = (-1) * 1.7976931348623158e+308;
    double min_of_f = 1.7976931348623158e+308;
    int rc = max_and_min(f, &max_of_f, &min_of_f);
    if (rc == 1)
    {
        printf("В файле содержатся не только числа\n");
        return 1;
    }
    if (rc == 2)
    {
        printf("Пустой файл\n");
        return 3;
    }
    double avg = (max_of_f + min_of_f) / 2.0;
    int res = 0;
    fseek(f, 0, SEEK_SET);
    process(f, &res, avg);
    printf("Результат %d", res);
}
