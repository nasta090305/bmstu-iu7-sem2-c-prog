#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include <stdint.h>
#include <inttypes.h>

int main(void)
{
    uint32_t res, res_bin;
    uint8_t a, b, c, d;
    int i;
    printf("Введите значения четырех байт: ");
    if (scanf("%"SCNu8"%"SCNu8"%"SCNu8"%"SCNu8, &a, &b, &c, &d) == 4)
    {
        res = 0;
        res = res | a;
        res = res << CHAR_BIT;
        res = (res | b) << CHAR_BIT;
        res = (res | c) << CHAR_BIT;
        res = res | d;
        res_bin = res;
        printf("Result: ");
        for (i = 0; i < CHAR_BIT * 4; i++)
        {
            printf("%"PRIu8, (res_bin >> (CHAR_BIT * 4 - 1 - i)) & 1);
        }
        int mask_for_one_byte = (1 << CHAR_BIT) - 1;
        d = res & mask_for_one_byte;
        res = res >> CHAR_BIT;
        c = res & mask_for_one_byte;
        res = res >> CHAR_BIT;
        b = res & mask_for_one_byte;
        res = res >> CHAR_BIT;
        a = res;
        printf(" " "%"PRIu8 " " "%"PRIu8 " " "%"PRIu8 " " "%"PRIu8 "\n", a, b, c, d);
    }
    else
    {
        printf("Error: Неверный ввод.");
        return 1;
    }
}
