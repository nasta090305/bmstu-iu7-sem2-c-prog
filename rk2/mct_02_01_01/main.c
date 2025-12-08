#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_NMAX 6

void print_all(FILE *f)
{
    char name[WORD_NMAX];
    int height;
    while (!feof(f))
    {
        if (fread(name, sizeof("abcde"), 1, f) == 1)
            printf("%s ", name);
        if (fread(&height, sizeof(int), 1, f) == 1)
            printf("%d\n", height);
    }
}

int add_in_the_end(FILE *f)
{
    char name[WORD_NMAX];
    int height;
    printf("Введите фамилию:\n");
    fgets(name, WORD_NMAX, stdin);
    if (strlen(name) != 5)
        return 1;
    printf("Введите рост:\n");
    if (scanf("%d", &height) != 1)
        return 2;
    fseek(f, 0, SEEK_END);
    fwrite(name, sizeof("abcde"), 1, f);
    fwrite(&height, sizeof(int), 1, f);
    return 0;
}

int del_student(FILE *f, int pos)
{
    fseek(f, 0, SEEK_END);
    int n = ftell(f) / (sizeof(int) + 5)

}

int main(int argc, char **argv)
{
    FILE *f;
    f = fopen(argv[1], "rb");
    print_all(f);
    fclose(f);
    f = fopen(argv[1], "ab");
    add_in_the_end(f);
    fclose(f);
    f = fopen(argv[1], "rb");
    print_all(f);
    fclose(f);
}
