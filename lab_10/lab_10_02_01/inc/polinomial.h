#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

typedef struct node_t node_t;

/**
 * @brief Хранит узел списка (коэффициент и степень монома)
 * 
 */
struct node_t
{
    int coef;
    int dg;
    node_t *next;
};

/**
 * @brief Create a node object
 * 
 * @param coef Коэффициент
 * @param dg Степень
 * @return node_t* Полученный узел
 */
node_t *create_node(int coef, int dg);

/**
 * @brief Добавляет элемент в список
 * 
 * @param list Список
 * @param node Узел
 */
void push(node_t **list, node_t *node);

/**
 * @brief Удаляет элемент из списка
 * 
 * @param list Список
 * @param node Удаленный узел
 * @return int Код ошибки
 */
int pop(node_t **list, node_t *node);

/**
 * @brief Считывает полином из файла
 * 
 * @param list Список
 * @return int Код ошибки
 */
int scan_polinom(node_t **list);

/**
 * @brief Выводит полином на экран
 * 
 * @param polin Полином
 */
void print_polinom(node_t *polin);

/**
 * @brief Освобождает память выделенную под хранение полинома
 * 
 * @param polin Полином
 */
void free_polinom(node_t **polin);

/**
 * @brief Находит значение полинома для данного значения неизвестной
 * 
 * @param polin Полином
 * @param a Значение неизвестной
 * @return int Значение полинома в данной точке
 */
int value(node_t *polin, int a);

/**
 * @brief Разделяет полином на четный и нечетный полиномы
 * 
 * @param polin Изначальный полином
 * @param even Четный полином
 * @param odd Нечетный полином
 */
void divide(node_t **polin, node_t **even, node_t **odd);

/**
 * @brief Находит производную полинома
 * 
 * @param polin Полином
 */
void derivative(node_t **polin);

/**
 * @brief Складывает два полинома
 * 
 * @param first Первый полином
 * @param second Второй полином
 * @param res Результат
 */
void sum(node_t *first, node_t *second, node_t **res);
