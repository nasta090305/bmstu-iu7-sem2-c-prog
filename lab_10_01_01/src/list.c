#include "list.h"
#include <string.h>

#define _GNU_SOURCE

int item_cmp(const void *a, const void *b)
{
    if (((item_t *) a)->price - ((item_t *) b)->price == 0)
        return strcmp(((item_t *) a)->product, ((item_t *) b)->product);
    return ((item_t *) a)->price - ((item_t *) b)->price;
}

node_t *create_node(item_t *item)
{
    node_t *node = malloc(sizeof(node_t));
    if (! node)
        return NULL;
    node->next = NULL;
    node->data = item;
    return node;
}

node_t *create_list(item_t data[], int arr_len)
{
    if (arr_len == 0)
        return NULL;
    node_t *head = create_node(&data[0]);
    node_t *cur = head;
    for (int i = 1; i < arr_len; i++)
    {
        node_t *node = create_node(&data[i]);
        cur->next = node;
        cur = cur->next;
    }
    return head;
}

void free_list(node_t *head)
{
    while (head != NULL)
    {
        node_t *temp = head;
        head = head->next;
        free(temp);
    }
}

void *pop_front(node_t **head)
{
    if (! head || ! *head)
        return NULL;
    void *item = (*head)->data;
    node_t *temp = (*head)->next;
    free(*head);
    *head = temp;
    return item;
}

void *pop_back(node_t **head)
{
    if (! head || ! (*head))
        return NULL;
    node_t *cur = *head;
    node_t *prev = NULL;
    while (cur->next)
    {
        prev = cur;
        cur = cur->next;
    }
    void *item = cur->data;
    if (prev)
        prev->next = NULL;
    else
        *head = NULL;
    free(cur);
    // if (! (*head)->next)
    // {
    //     void *item = (*head)->data;
    //     free(*head);
    //     return item;
    // }
    // node_t *temp = *head;
    // for (; temp->next->next != NULL; temp = temp->next);
    // void *item = temp->next->data;
    // free(temp->next);
    // temp->next = NULL;
    return item;
}

void append(node_t **head_a, node_t **head_b)
{
    if (! head_a || ! head_b)
        return;
    if (! *head_a)
    {
        *head_a = *head_b;
        *head_b = NULL;
        return;
    }
    node_t *temp = *head_a;
    for (; temp->next != NULL; temp = temp->next);
    temp->next = *head_b;
    *head_b = NULL;
}

void sorted_insert(node_t **head, node_t *element, int (*comparator)(const void *, const void *))
{
    if (! head)
        return;
    if (*head == NULL)
    {
        *head = element;
        return;
    }
    node_t *cur = *head; 
    node_t *prev = NULL;
    while (cur && comparator(element->data, cur->data) > 0)
    {            
        prev = cur;
        cur = cur->next;
    }
    element->next = cur;
    if (prev)
        prev->next = element;
    else
        *head = element;
    // if (comparator(*head, element) > 0)
    // {
    //     element->next = *head;
    //     *head = element;
    //     return;
    // }
    // node_t *cur;
    // for (cur = *head; cur->next && comparator(cur->next, element) < 0; cur = cur->next);
    // node_t *temp = cur->next;
    // cur->next = element;
    // element->next = temp;
}

node_t *sort(node_t *head, int (*comparator)(const void *, const void *))
{
    if (! head)
        return head;
    node_t *sorted = NULL;
    for (node_t *cur = head; cur != NULL; cur = cur->next)
    {
        node_t *node = create_node(cur->data);
        // printf("node ----- ");
        // print_list(node, stdout);
        sorted_insert(&sorted, node, comparator);
    }
    free_list(head);
    return sorted;
}

void print_list(node_t *head, FILE *f)
{
    for (node_t *cur = head; cur != NULL; cur = cur->next)
        fprintf(f, "%s\n%d\n", ((item_t *)cur->data)->product, ((item_t *)cur->data)->price);
}

int scan_str(char **str, size_t *n, FILE *f)
{
    if (getline(str, n, f) == -1)
    {
        free(*str);
        return EXIT_FAILURE;
    }
    if (strlen(*str) == 0)
    {
        free(*str);
        return 1;
    }
    (*str)[strlen(*str) - 1] = '\0';
    if (strlen(*str) == 0)
    {
        free(*str);
        return 1;
    }
    return EXIT_SUCCESS;
}

int expand_arr(item_t **data, int *allocated)
{
    item_t *temp = realloc(*data, (*allocated + 5) * sizeof(item_t));
    if (! temp)
        return EXIT_FAILURE;
    *data = temp;
    *allocated += 5;
    return EXIT_SUCCESS;
}

int scan_data(FILE *f, item_t **data, int *allocated, int *arr_len)
{
    *arr_len = 0;
    item_t *item = malloc(sizeof(item_t));
    if (! item)
        return EXIT_FAILURE;
    if (getc(f) == EOF)
    {
        free(item);
        return EXIT_SUCCESS;
    }
    fseek(f, SEEK_SET, 0);
    while (! feof(f))
    {
        item->product = NULL;
        item->price = 0;
        size_t n = 0;
        if (scan_str(&item->product, &n, f) != EXIT_SUCCESS)
        {
            free(item);
            return EXIT_FAILURE;
        }
        if (fscanf(f, "%d\n", &item->price) != 1)
        {
            free(item->product);
            free(item);
            return EXIT_FAILURE;
        }
        if (++(*arr_len) > *allocated)
        {
            if (expand_arr(data, allocated) != 0)
            {
                free(item->product);
                free(item);
                return EXIT_FAILURE;
            }
        }
        (*data)[*arr_len - 1].price = item->price;
        (*data)[*arr_len - 1].product = item->product;
    }
    free(item);
    return EXIT_SUCCESS;
}

void free_array(item_t *array, int arr_len)
{
    for (int i = 0; i < arr_len; i++)
        free(array[i].product);
    free(array);
}
