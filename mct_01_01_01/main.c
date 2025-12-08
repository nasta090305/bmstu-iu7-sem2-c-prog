#include <stdio.h>
#include <math.h>

int main(void)
{
    double x;
    printf("Введите значение х:\n");
    if (scanf("%lf", &x) != 1)
    {
        printf("Некорректный ввод\n");
        return 1;
    }
    double eps;
    printf("Введите значение eps:\n");
    if (scanf("%lf", &eps) != 1)
    {
        printf("Некорректный ввод\n");
        return 1;
    }
    double s = 0;
    int i = 3;
    double a = -1.0 * x / ((i - 1.0) * (1.0 - i * i - i));
    i++;
    while (fabs(a) > eps)
    {
        s += a;
        a = a * x * (1 - (i - 1) * (i - 1) - (i - 1)) / ((i - 1) * (1 - i * i - i));
        i++;
    }
    printf("Сумма равна %g\n", s);
    double f = sin(atan(x));
    printf("f(x) = sin(arctan(x)) = %+.5lf\n", f);
}
