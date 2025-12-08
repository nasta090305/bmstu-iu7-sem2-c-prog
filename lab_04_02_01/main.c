#include "my_string.h"

int main(void)
{
    char str[STR_NMAX] = "";
    printf("Введите строку:\n");
    fgets(str, sizeof(str), stdin);
    size_t n = strlen(str);
    if (n == 0)
        return EMPTY_STRING_ERROR;
    if (str[n - 1] == '\n')
        str[n - 1] = '\0';
    else
        return STRING_LENGHT_ERROR;
    char arr[STR_NMAX][WORD_NMAX];
    size_t arrlen = 0;
    if (get_array_of_words(arr, &arrlen, str) == 1)
        return WORD_LENGHT_ERROR;
    if (arrlen == 0)
        return EMPTY_STRING_ERROR;
    sort_str(arr, arrlen);
    printf("Result: ");
    for (size_t i = 0; i < arrlen - 1; i++)
        printf("%s ", arr[i]);
    printf("%s", arr[arrlen - 1]);
}
