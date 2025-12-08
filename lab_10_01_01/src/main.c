#include "list.h"

#define ARGS_ERROR 1
#define FILE_ERROR 2
#define DATA_ERROR 3
#define EMPTY_ERROR 4
#define _GNU_SOURCE

item_t *read_from_file(char *filename, int *allocated, int *arr_len)
{
    FILE *f = fopen(filename, "r");
    if (!f)
        return NULL;
    item_t *data = malloc(sizeof(item_t) * *allocated);
    if (scan_data(f, &data, allocated, arr_len) != 0)
    {
        free_array(data, *arr_len);
        return NULL;
    }
    fclose(f);
    return data;
}

void free_everything(node_t *head1, node_t *head2, item_t *data1, item_t *data2, int arr1_len, int arr2_len)
{
    free_list(head1);
    free_list(head2);
    free_array(data1, arr1_len);
    free_array(data2, arr2_len);
}

int main(int argc, char **argv)
{
    if (argc != 4)
        return ARGS_ERROR;
    FILE *f;
    int allocated1 = 5, arr1_len = 0;
    int allocated2 = 5, arr2_len = 0;
    item_t *data1 = read_from_file(argv[1], &allocated1, &arr1_len);
    item_t *data2 = read_from_file(argv[2], &allocated2, &arr2_len);
    node_t *head1 = create_list(data1, arr1_len);
    node_t *head2 = create_list(data2, arr2_len);
    append(&head1, &head2);
    head1 = sort(head1, item_cmp);
    if (pop_front(&head1) == NULL)
    {
        free_everything(head1, head2, data1, data2, arr1_len, arr2_len);
        return EMPTY_ERROR;
    }
    if (pop_back(&head1) == NULL)
    {
        free_everything(head1, head2, data1, data2, arr1_len, arr2_len);
        return EMPTY_ERROR;
    }
    f = fopen(argv[3], "w");
    if (! f)
    {
        free_everything(head1, head2, data1, data2, arr1_len, arr2_len);
        return FILE_ERROR;
    }
    print_list(head1, f);
    fclose(f);
    free_everything(head1, head2, data1, data2, arr1_len, arr2_len);
}