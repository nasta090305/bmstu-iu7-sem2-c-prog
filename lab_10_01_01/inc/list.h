#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct node node_t;

/**
 * @brief Структура для хранения узла списка
 * 
 */
struct node
{
    void *data;
    node_t *next;
};

/**
 * @brief Структура для хранения информации о продукте
 * 
 */
typedef struct
{
    char *product;
    int price;
} item_t;

/**
 * @brief Create a node object
 * 
 * @param item Продукт, который хранится в данном узле
 * @return node_t* Сам узел
 */
node_t *create_node(item_t *item);

/**
 * @brief Create a list object
 * 
 * @param data Массив с данными
 * @param arr_len Длина массива
 * @return node_t* Указатель на голову списка
 */
node_t *create_list(item_t data[], int arr_len);

/**
 * @brief Освобождает память, выделенную под список
 * 
 * @param head указатель на голову списка
 */
void free_list(node_t *head);

/**
 * @brief Удаляет элемент из головы списка
 * 
 * @param head указатель на голову списка
 * @return void* указатель на данные, которые хранились в удаленном узле
 */
void *pop_front(node_t **head);

/**
 * @brief Удаляет элемент из конца списка
 * 
 * @param head указатель на голову списка
 * @return void* указатель на данные, которые хранились в удаленном узле
 */
void *pop_back(node_t **head);

/**
 * @brief Добавляет список Б в конец списка А
 * 
 * @param head_a список А
 * @param head_b список Б
 */
void append(node_t **head_a, node_t **head_b);

/**
 * @brief Считывает данные из файла в массив
 * 
 * @param f Файл
 * @param data Массив
 * @param allocated Размер выделенной памяти
 * @param arr_len Длина массива
 * @return int Код ошибки
 */
int scan_data(FILE *f, item_t **data, int *allocated, int *arr_len);

/**
 * @brief Выводит в файл f список
 * 
 * @param head Указатель на голову списка
 * @param f Файл
 */
void print_list(node_t *head, FILE *f);

/**
 * @brief Вставляет в отсортированный список элемент, не нарушая сортировки
 * 
 * @param head Указатель на голову списка
 * @param element Элемент
 * @param comparator Функция для сравнения элементов
 */
void sorted_insert(node_t **head, node_t *element, int (*comparator)(const void *, const void *));

/**
 * @brief Сортирует список методом вставок
 * 
 * @param head Указатель на голову списка
 * @param comparator Функция для сравнения элементов
 * @return node_t* Отсортированный список
 */
node_t *sort(node_t *head, int (*comparator)(const void *, const void *));

/**
 * @brief Освобождает память выделенную под массив
 * 
 * @param array Массив
 * @param arr_len Длина массива
 */
void free_array(item_t *array, int arr_len);

/**
 * @brief Функция сравнивающая два элемента
 * 
 * @param a Первый элемент
 * @param b Второй элемент
 * @return int больше 0, если первый элемент больше второго, меньше нуля, если второй больше первого, в противном случае 0
 */
int item_cmp(const void *a, const void *b);
