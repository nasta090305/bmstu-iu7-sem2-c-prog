#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define INPUT_ERROR 1
#define ARRAY_LENGTH_ERROR 2
#define NO_PRIMES_ERROR 3
#define NMAX 1024
#define N 10

int input_array(size_t n, int arr[])
{
    for (size_t i = 0; i < n; i++)
        if (scanf("%d", &arr[i]) != 1)
            return 1;
    return 0;
}

void print_array(size_t n, int arr[])
{
    for (size_t i = 0; i < n; i++)
        printf("%d\n", arr[i]);
}

int is_prime(int x)
{
    if (abs(x) == 1)
        return 0;
    if (x <= 0)
        return 0;
    if (x % 2 == 0)
        return x == 2;
    for (int i = 3; i < (int) sqrt(x) + 1; i = i + 2)
        if (x % i == 0)
            return 0;
    return 1;
}

int copy_primes(size_t *pres_arr_len, int res_arr[], size_t n, int arr[])
{
    *pres_arr_len = 0;
    for (size_t i = 0; i < n; i++)
        if (is_prime(arr[i]))
        {
            res_arr[*pres_arr_len] = arr[i];
            (*pres_arr_len)++;
        }
    return *pres_arr_len == 0;
}

int main(void)
{
    int arr[NMAX];
    size_t n;
    int res_arr[NMAX];
    size_t res_arr_len;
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
    if (copy_primes(&res_arr_len, res_arr, n, arr) == 1)
    {
        printf("В массиве нет простых чисел.\n");
        return NO_PRIMES_ERROR;
    }
    printf("Полученный массив:\n");
    print_array(res_arr_len, res_arr);
    return 0;
}
