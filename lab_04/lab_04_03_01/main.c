#include "my_string.h"
#define WORD_LENGHT_ERROR 1
#define STRING_LENGHT_ERROR 2
#define EMPTY_STRING_ERROR 3

int main(void)
{
    char str[STR_NMAX] = "";
    printf("Введите строку:\n");
    fgets(str, sizeof(str), stdin);
    size_t n = strlen(str);
    if (n == 0)
    {
        printf("Задана пустая строка\n");
        return EMPTY_STRING_ERROR;
    }
    if (str[n - 1] == '\n')
        str[n - 1] = '\0';
    else
    {
        printf("Слишком длинная строка\n");
        return STRING_LENGHT_ERROR;
    }
    char arr[STR_NMAX][WORD_NMAX];
    size_t arrlen = 0;
    if (get_array_of_words(arr, &arrlen, str) == 1)
    {
        printf("Слишком длинное слово\n");
        return WORD_LENGHT_ERROR;
    }
    char res[STR_NMAX] = "";
    get_new_string(res, arr, &arrlen);
    if (strlen(res) != 0)
    {
        if (res[strlen(res) - 1] == ' ')
            res[strlen(res) - 1] = '\0';
        printf("Result: %s\n", res);
        return 0;
    }
    printf("Получена пустая строка\n");
    return EMPTY_STRING_ERROR;
}
