#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define EPS 1e-8

double dist(double x1, double y1, double x2, double y2)
{
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

int main(void)
{
    double xa, ya;
    double xb, yb;
    double xc, yc;
    double ab, bc, ac;
    double s;
    double p;
    printf("Введите координаты первой точки:\n");
    if ((scanf("%lf%lf", &xa, &ya)) != 2)
    {
        printf("Ошибка ввода. Требуется два числа.\n");
        return 1;
    }
    printf("Введите координаты второй точки:\n");
    if ((scanf("%lf%lf", &xb, &yb)) != 2)
    {
        printf("Ошибка ввода. Требуется два числа.\n");
        return 1;
    }
    printf("Введите координаты третьей точки:\n");
    if ((scanf("%lf%lf", &xc, &yc)) != 2)
    {
        printf("Ошибка ввода. Требуется два числа.\n");
        return 1;
    }
    ab = dist(xa, ya, xb, yb);
    bc = dist(xb, yb, xc, yc);
    ac = dist(xa, ya, xc, yc);
    p = (ab + bc + ac) / 2.0;
    s = sqrt(p * (p - ab) * (p - bc) * (p - ac));
    if (s < EPS)
    {
        printf("Площадь должна быть положительной\n");
        return 2;
    }
    printf("s = %.6lf", s);
    return 0;
}
