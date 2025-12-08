#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MY_PI acos(-1.0)
#define EPS 1e-8

int main(void)
{
    double greater_base, lesser_base;
    double angle;
    double height, area;
    printf("Введите основания трапеции:\n");
    if (scanf("%lf%lf", &greater_base, &lesser_base) != 2)
    {
        printf("Ошибка ввода. Требуются числа\n");
        return 1;
    }
    if (fabs(lesser_base - greater_base) < EPS)
    {
        printf("Ошибка ввода. Основания не могут быть равны\n");
        return 4;
    }
    if (lesser_base > greater_base)
    {
        area = lesser_base;
        lesser_base = greater_base;
        greater_base = area;
    }
    if (lesser_base <= 0.0)
    {
        printf("Ошибка ввода. Основание трапеции должно быть положительным\n");
        return 2;
    }
    printf("Введите угол у большего основания:\n");
    if (scanf("%lf", &angle) != 1)
    {
        printf("Ошибка ввода. Требуется число\n");
        return 1;
    }
    if (angle >= 90.0 || angle <= 0.0)
    {
        printf("Ошибка ввода. Угол должен быть острым\n");
        return 3;
    }
    angle = angle / 180.0 * MY_PI;
    height = (greater_base - lesser_base) * tan(angle) / 2.0;
    area = height * (greater_base + lesser_base) / 2.0;
    printf("Area of the trapezoid is %.6lf\n", area);
    return 0;
}
