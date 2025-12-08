#include <stdlib.h>
#include <stdio.h>

#define INPUT_ERROR 1
#define ARRAY_LENGTH_ERROR 2
#define NO_ODDS_ERROR 3
#define NMAX 1024
#define N 10

int input_array(size_t n, int arr[])
{
    for (size_t i = 0; i < n; i++)
        if (scanf("%d", &arr[i]) != 1)
            return 1;
    return 0;
}

int product_of_odds(size_t n, int arr[], int *pres)
{
    int count = 0;
    for (size_t i = 0; i < n; i++)
        if (arr[i] % 2 != 0)
        {
            *pres *= arr[i];
            count++;
        }
    return count == 0;
}

int main(void)
{
    int arr[NMAX];
    size_t n;
    printf("Введите количество чисел в массиве:\n");
    if (scanf("%zu", &n) != 1)
    {
        printf("Необходим ввод числа\n");
        return INPUT_ERROR;
    }
    if (n > N || n <= 0)
    {
        printf("Некорректное количество элементов в массиве, ожидалось от нуля до десяти\n");
        return ARRAY_LENGTH_ERROR;
    }
    printf("Введите элементы массива:\n");
    if (input_array(n, arr) == 1)
    {
        printf("Необходим ввод числа\n");
        return INPUT_ERROR;
    }
    int res = 1;
    if (product_of_odds(n, arr, &res) == 1)
    {
        printf("В массиве нет нечетных чисел.\n");
        return NO_ODDS_ERROR;
    }
    printf("Произведение нечетных чисел в массиве: %d", res);
    return 0;
}
