#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    double x, g;
    int count;
    count = 0;
    printf("Вводите элементы по одному (конец ввода - отрицательное число):\n");
    g = 0;
    if (scanf("%lf", &x) != 1)
    {
        printf("Ошибка ввода. Требуется число.\n");
        return 1;
    }
    while (x >= 0)
    {
        count++;
        g += sqrt(x / count);
        if (scanf("%lf", &x) != 1)
        {
            printf("Ошибка ввода. Требуется число.\n");
            return 1;
        }
    }
    if (count == 0)
    {
        printf("Ошибка ввода. Требуется непустая последовательность\n");
        return 2;
    }
    g = sin(g);
    printf("g = %.6lf\n", g);
    return 0;
}
