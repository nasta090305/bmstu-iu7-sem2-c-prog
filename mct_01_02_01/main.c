#include <stdio.h>
#include <stdlib.h>

#define NMAX 1024

/*
Функция принимает на вход целочисленный массив arr и его размер типа size_t
Считывает с клавиатуры количество символов равное размеру массива и
записывает их в массив. Возвращает целое число: ошибку return code = 1 при некорректном вводе
или return code = 0 при успехе.
*/
int input_array(int arr[], size_t n)
{
    for (size_t i = 0; i < n; i++)
        if (scanf("%d", &arr[i]) != 1)
            return 1;
    return 0;
}


/*
Функция принимает на вход целочисленный массив arr и его размер типа size_t
Выводит массив поэлементно на экран. Ничего не возвращает
*/
void print_array(int arr[], size_t n)
{
    for (size_t i = 0; i < n; i++)
        printf("%d\n", arr[i]);
}

/*
Функция принимает на вход целочисленный массив arr, указатель pn на переменную, хранящую его размер
и индекс элемента
Удаляет из массива элемент по индексу, сдвигая все последующие элементы на один влево
Уменьшает значение размера массива на единицу
При указании некорректного индекса - undefined behavior
*/
void delete_elem(int arr[], size_t *pn, size_t id)
{
    for (size_t i = id; i < (*pn - 1); i++)
        arr[i] = arr[i + 1];
    (*pn)--;
}

/*
Функция принимает на вход целочисленный массив arr и указатель pn на переменную, хранящую его размер
Удаляет из массива все нечетные элементы, соответственно уменьшает значение его размера
При получении пустого массива return code = 1, непустого - return code = 0
*/
int filter(int arr[], size_t *pn)
{
    for (size_t i = 0; i < *pn; i++)
        if (arr[i] % 2 != 0)
        {
            delete_elem(arr, pn, i);
            i--;
        }
    return *pn == 0;
}

/*
Функция принимает на вход целочисленный массив arr, указатель на переменную, хранящую его размер,
индекс элемента id и целое число k
Вставляет число k на место id элемента, сдвигая все остальные элементы вправо.
Увеличивает размер массива на 1
При некорректном индексе или memory overlap - undefined behavior 
*/
void insert_elem(int arr[], size_t *pn, size_t id, int k)
{
    for (size_t i = *pn; i > id; i--)
        arr[i + 1] = arr[i];
    arr[id + 1] = arr[id];
    arr[id] = k;
    (*pn)++;
}

/*
Функция принимает на вход целочисленный массив arr, указатель на переменную, хранящую его размер, и целое число k
После каждого трехзначного числа массива вставляет число k. Соответственно увеличивает размер массива
При memory overlap - undefined behavior
*/
void insert_k(int arr[], size_t *pn, int k)
{
    for (size_t i = 0; i < *pn; i++)
        if ((arr[i] < 1000 && arr[i] > 99) || (arr[i] > -1000 && arr[i] < -99))
        {
            insert_elem(arr, pn, i + 1, k);
            i++;
        }
}

int main()
{
    int k;
    printf("Введите число, которое необходимо будет добавить в массив:\n");
    if (scanf("%d", &k) != 1)
    {
        printf("Неверный ввод\n");
        return 1;
    }
    int arr[NMAX];
    size_t n;
    printf("Введите количество элементов в массиве:\n");
    if (scanf("%zu", &n) != 1 || n > NMAX || n <= 0)
    {
        printf("Неверный ввод\n");
        return 1;
    }
    printf("Введите элементы массива:\n");
    if (input_array(arr, n) == 1)
    {
        printf("Неверный ввод\n");
        return 1;
    }
    if (filter(arr, &n) == 1)
    {
        printf("Получен пустой массив.\n");
        return 0;
    }
    insert_k(arr, &n, k);
    printf("Полученный массив:\n");
    print_array(arr, n);
    return 0;
}
