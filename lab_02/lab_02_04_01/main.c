#include <stdio.h>
#include <stdlib.h>

#define EMPTY_ARRAY_ERROR 1
#define ARRAY_LENGTH_ERROR 100
#define NMAX 1024
#define N 10

void input_array(size_t *pn, int arr[])
{
    while ((*pn < N + 1) && (scanf("%d", &arr[(*pn)]) == 1))
        (*pn)++;
}

void print_array(size_t n, int arr[])
{
    for (size_t i = 0; i < n; i++)
        printf("%d\n", arr[i]);
}

void insert_elem(int arr[], int x, size_t id, size_t n)
{
    for (size_t i = n; i > id; i--)
        arr[i + 1] = arr[i];
    arr[id + 1] = arr[id];
    arr[id] = x;
}

void insertion_sort(size_t n, int arr[])
{
    for (size_t i = 1; i < n; i++)
    {
        size_t j = 0;
        while ((arr[j] < arr[i]) && (j < i))
            j++;
        if (j != i)
            insert_elem(arr, arr[i], j, i - 1);
    }
}

int main(void)
{
    size_t n = 0;
    int arr[NMAX];
    printf("Введите массив (по концевому признаку)\n");
    input_array(&n, arr);
    if (n == 0)
    {
        printf("Массив не должен быть пустым\n");
        return EMPTY_ARRAY_ERROR;
    }
    if (n == N + 1)
    {
        insertion_sort(n - 1, arr);
        print_array(n - 1, arr);
        return ARRAY_LENGTH_ERROR;
    }
    insertion_sort(n, arr);
    printf("Отсортированный массив:\n");
    print_array(n, arr);
    return 0;
}
