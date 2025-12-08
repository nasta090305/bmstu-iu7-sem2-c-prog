#include "polinomial.h"

node_t *create_node(int coef, int dg)
{
    node_t *node = malloc(sizeof(node_t));
    node->coef = coef;
    node->dg = dg;
    node->next = NULL;
    return node;
}

void push(node_t **list, node_t *node)
{
    if (! *list)
    {
        *list = node;
        return;
    }
    node_t *temp = *list;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = node;
}

int scan_polinom(node_t **list)
{
    int prev_dg = 0, coef, dg;
    char sep;
    while (scanf("%d", &coef) == 1)
        if (scanf("%d", &dg) == 1 && dg >= 0 && (prev_dg > dg || prev_dg == 0))
        {
            node_t *node = create_node(coef, dg);
            // printf("el : %d - %d, pt: %p\n", node->coef, node->dg, (void*) node);
            push(list, node);
            prev_dg = dg;
            if ((sep = getchar()) != ' ')
            {
                if (sep != '\n')
                {
                    free_polinom(list);
                    return EXIT_FAILURE;
                }
                else
                    return EXIT_SUCCESS;
            }
        }
        else
        {
            free_polinom(list);
            return EXIT_FAILURE;
        }   
    free_polinom(list); 
    return EXIT_FAILURE;
}

int pop(node_t **list, node_t *node)
{
    if (! *list)
        return EXIT_FAILURE;
    *node = **list;
    node_t *temp = *list;
    *list = (*list)->next;
    free(temp);
    return EXIT_SUCCESS;
}

void print_polinom(node_t *polin)
{
    for (node_t *cur = polin; cur != NULL; cur = cur->next)
        printf("%d %d ", cur->coef, cur->dg);
    printf("L\n");
}

void free_polinom(node_t **polin)
{
    node_t node;
    while (pop(polin, &node) == EXIT_SUCCESS);
}

void divide(node_t **polin, node_t **even, node_t **odd)
{
    node_t node_temp;
    node_t *node;
    while (pop(polin, &node_temp) == EXIT_SUCCESS)
    {
        node = create_node(node_temp.coef, node_temp.dg);
        if (node->dg % 2 == 0)
            push(even, node);
        else
            push(odd, node);
    }
}

int value(node_t *polin, int a)
{
    int res = 0;
    for (node_t *cur = polin; cur != NULL; cur = cur->next)
        res += cur->coef * pow(a, cur->dg);
    return res;
}

void derivative(node_t **polin)
{
    node_t *cur = *polin;
    if (cur->next == NULL)
    {
        if (cur->dg == 0)
        {
            free_polinom(polin);
            *polin = NULL;
            return;
        }
        else
        {
            cur->coef *= cur->dg;
            cur->dg--;
            return;
        }
    }
    for (; cur->next->next != NULL; cur = cur->next)
    {
        cur->coef *= cur->dg;
        cur->dg--; 
    }
    cur->coef *= cur->dg;
    cur->dg--;
    if (cur->next->dg == 0)
    {
        free(cur->next);
        cur->next = NULL;
    }
    else
    {
        cur->next->coef *= cur->next->dg;
        cur->next->dg--;
    }
}

void sum_monom(node_t **res, node_t **cur1, node_t **cur2)
{
    if ((*cur1)->dg > (*cur2)->dg)
    {
        node_t *node = create_node((*cur1)->coef, (*cur1)->dg);
        push(res, node);
        (*cur1) = (*cur1)->next;
    }
    else if ((*cur1)->dg < (*cur2)->dg)
    {
        node_t *node = create_node((*cur2)->coef, (*cur2)->dg);
        push(res, node);
        *cur2 = (*cur2)->next;
    }
    else
    {
        node_t *node = create_node((*cur1)->coef + (*cur2)->coef, (*cur1)->dg);
        push(res, node);
        (*cur1) = (*cur1)->next;
        *cur2 = (*cur2)->next;
    }
}

void sum(node_t *first, node_t *second, node_t **res)
{
    node_t *cur1 = first;
    node_t *cur2 = second;
    while (cur1 || cur2)
    {
        if (cur1 && cur2)
            sum_monom(res, &cur1, &cur2);
        else if (cur1)
        {
            node_t *node = create_node(cur1->coef, cur1->dg);
            push(res, node);
            cur1 = cur1->next;
        }
        else if (cur2)
        {
            node_t *node = create_node(cur2->coef, cur2->dg);
            push(res, node);
            cur2 = cur2->next;
        }
    }
}