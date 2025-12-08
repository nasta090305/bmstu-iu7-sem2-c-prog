#include "process.h"
#include "limits.h"

int main(void)
{
    int first_max = INT_MIN;
    int second_max = INT_MIN;

    if (process(stdin, &first_max, &second_max) < 0)
    {
        printf("Недостаточно данных\n");
        return 1;
    }

    printf("Первый максимум - %d ; второй максимум - %d", first_max, second_max);
}
