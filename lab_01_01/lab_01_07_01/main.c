#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define EPS 1e-8



int main(void)
{
    double x, eps;
    double f, s, abs_err, rel_err;
    double prev;
    int count;
    printf("Введите x и эпсилон:\n");
    if (scanf("%lf%lf", &x, &eps) != 2)
    {
        printf("Ошибка ввода. Требуются два числа.");
        return 1;
    }
    if (eps <= 0 || eps > 1)
    {
        printf("Эпсилон должен быть в диапазоне (ноль, один]\n");
        return 2;
    }
    f = sin(x);
    prev = x;
    count = 2;
    s = 0.0;
    while (fabs(prev) >= eps)
    {
        s += prev;
        prev = prev * (-1.0) * x * x / (count * (count + 1));
        count += 2;
    }
    abs_err = fabs(f - s);
    rel_err = abs_err / fabs(f);
    printf("s = %.6lf ; f =  %.6lf ; абсолютная погрешность = %.6lf ;\
    относительная погрешность = %.6lf\n", s, f, abs_err, rel_err);
    return 0;
}
