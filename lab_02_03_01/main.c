#include <stdio.h>
#include <stdlib.h>

#define INPUT_ERROR 1
#define ARRAY_LENGTH_ERROR 2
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

void insert_elem(int arr[], size_t *pn, int x, size_t id)
{
    for (size_t i = *pn; i > id; i--)
        arr[i + 1] = arr[i];
    arr[id + 1] = arr[id];
    arr[id] = x;
    (*pn)++;
}

int insert_fibonacci(size_t *pn, int arr[])
{
    int f0 = 0;
    int f1 = 1;
    for (size_t i = 0; i < *pn; i++)
        if (arr[i] % 3 == 0)
        {
            insert_elem(arr, pn, f0, ++i);
            int temp = f0;
            f0 = f1;
            f1 = f0 + temp;
        }
    return 0;
}

int main(void)
{
    size_t n;
    int arr[NMAX];
    printf("Введите количество чисел в массиве:\n");
    if (scanf("%zu", &n) != 1)
    {
        printf("Необходим ввод числа\n");
        return INPUT_ERROR;
    }
    if (n > N || n <= 0)
    {
        printf("Некорректное количество элементов в массиве, ожидалось от нуля до десяти\n");
        return 2;
    }
    printf("Введите элементы массива:\n");
    if (input_array(n, arr) == 1)
    {
        printf("Необходим ввод числа\n");
        return INPUT_ERROR;
    }
    insert_fibonacci(&n, arr);
    printf("Полученный массив:\n");
    print_array(n, arr);
    return 0;
}
