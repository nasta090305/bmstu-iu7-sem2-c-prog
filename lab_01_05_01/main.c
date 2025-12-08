#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int a, d;
    int q, r;
    printf("Введите числа a и d:\n");
    if (scanf("%d%d", &a, &d) != 2)
    {
        printf("Ошибка ввода. Требуется два целых числа\n");
        return 1;
    }
    if ((a <= 0) || (d <= 0))
    {
        printf("Ошибка ввода. Требуются положительные числа\n");
        return 2;
    }
    q = 0;
    while (a >= d)
    {
        q++;
        a -= d;
    }
    r = a;
    printf("Частное = %d ; остаток = %d\n", q, r);
    return 0;
}
