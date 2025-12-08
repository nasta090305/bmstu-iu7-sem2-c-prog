#include "process.h"

void from_txt_to_bin(FILE *f, char *name)
{
    char *name_of_bin = strtok(name, ".");
    strcat(name_of_bin, ".bin");
    FILE *b = fopen(name_of_bin, "wb");
    int num;
    while (fscanf(f, "%d", &num) == 1)
        fwrite(&num, sizeof(int), 1, b);
    fclose(b);
}

void create_file(FILE *f)
{
    int count = rand() % 20 + 3;
    int num;
    for (int i = 0; i < count; i++)
    {
        num = rand();
        fwrite(&num, sizeof(int), 1, f);
    }
}

int amount_of_numbers(FILE *f)
{
    int cur_pos = ftell(f);
    fseek(f, 0, SEEK_END);
    int n = ftell(f) / sizeof(int);
    fseek(f, cur_pos, SEEK_SET);
    return n;
}

int print_file(FILE *f)
{
    int num;
    for (int i = 0; i < amount_of_numbers(f); i++)
    {
        if (fread(&num, sizeof(int), 1, f) != 1)
            return 1;
        printf("%d\n", num);
    }
    return 0;
}

int get_number_by_pos(int *num, FILE *f, int id)
{
    int cur_pos = ftell(f);
    fseek(f, id * sizeof(int), SEEK_SET);
    if (fread(num, sizeof(int), 1, f) != 1)
        return 1;
    fseek(f, cur_pos, SEEK_SET);
    return 0;
}

void put_number_by_pos(FILE *f, int id, int num)
{
    int cur_pos = ftell(f);
    fseek(f, id * sizeof(int), SEEK_SET);
    fwrite(&num, sizeof(int), 1, f);
    fseek(f, cur_pos, SEEK_SET);
}

int bubble_sort(FILE *f)
{
    int n = amount_of_numbers(f);
    int num1, num2 = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            if (get_number_by_pos(&num1, f, j) + get_number_by_pos(&num2, f, j + 1))
                return 1;
            if (num1 > num2)
            {
                put_number_by_pos(f, j, num2);
                put_number_by_pos(f, j + 1, num1);
            }
        }
    return 0;
}
