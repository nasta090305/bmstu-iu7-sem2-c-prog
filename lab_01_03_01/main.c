#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    double v1, t1;
    double v2, t2;
    double v, t;
    printf("Введите объем и температуру воды во первом сосуде:\n");
    if (scanf("%lf%lf", &v1, &t1) != 2)
    {
        printf("Ошибка ввода. Необходимы два числа.\n");
        return 1;
    }
    if (v1 < 0) 
    {
        printf("Ошибка ввода. Объем не может быть отрицательным\n");
        return 2;
    }
    printf("Введите объем и температуру воды во втором сосуде:\n");
    if (scanf("%lf%lf", &v2, &t2) != 2)
    {
        printf("Ошибка ввода. Необходимы два числа.\n");
        return 1;
    }
    if (v2 < 0) 
    {
        printf("Ошибка ввода. Объем не может быть отрицательным\n");
        return 2;
    }
    v = v1 + v2;
    t = (v1 * t1 + v2 * t2) / v;
    printf("V = %.6lf ; T = %.6lf\n", v, t);
    return 0;
}
