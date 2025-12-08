#include "polinomial.h"

#define SIZE_OF_COMMAND 5

int main_val(void)
{
    node_t *polin = NULL;
    int a;
    if (scan_polinom(&polin) == EXIT_FAILURE)
        return EXIT_FAILURE;
    if (scanf("%d", &a) != 1)
    {
        free_polinom(&polin);
        return EXIT_FAILURE;
    }
    printf("%d\n", value(polin, a));
    free_polinom(&polin);
    return EXIT_SUCCESS;
}

int main_dvd(void)
{
    node_t *polin = NULL, *even = NULL, *odd = NULL;
    if (scan_polinom(&polin) == EXIT_FAILURE)
        return EXIT_FAILURE;
    divide(&polin, &even, &odd);
    print_polinom(even);
    print_polinom(odd);
    free_polinom(&polin);
    free_polinom(&even);
    free_polinom(&odd);
    return EXIT_SUCCESS;
}

int main_ddx(void)
{
    node_t *polin = NULL;
    if (scan_polinom(&polin) == EXIT_FAILURE)
        return EXIT_FAILURE;
    derivative(&polin);
    print_polinom(polin);
    free_polinom(&polin);
    return EXIT_SUCCESS;
}

int main_sum(void)
{
    node_t *polin1 = NULL;
    node_t *polin2 = NULL;
    if (scan_polinom(&polin1) == EXIT_FAILURE)
        return EXIT_FAILURE;
    if (scan_polinom(&polin2) == EXIT_FAILURE)
    {
        free_polinom(&polin1);
        return EXIT_FAILURE;
    }
    node_t *res = NULL;
    sum(polin1, polin2, &res);
    print_polinom(res);
    free_polinom(&polin1);
    free_polinom(&polin2);
    free_polinom(&res);
    return EXIT_SUCCESS;
}

int main(void)
{
    char command[SIZE_OF_COMMAND];
    if (fgets(command, 5, stdin) == NULL)
        return EXIT_FAILURE;
    if (strlen(command) == 0 || strlen(command) == 1)
        return EXIT_FAILURE;
    if (command[strlen(command) - 1] == '\n')
        command[strlen(command) - 1] = '\0';
    else
        return EXIT_FAILURE;
    if (strcmp(command, "val") == 0)
    {
        return main_val();
    }
    else if (strcmp(command, "dvd") == 0)
    {
        return main_dvd();
    }
    else if (strcmp(command, "ddx") == 0)
    {
        return main_ddx();
    }
    else if (strcmp(command, "sum") == 0)
    {
        return main_sum();
    }
    else 
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}