#include "my_string.h"
#define WORD_LENGHT_ERROR 1
#define STRING_LENGHT_ERROR 2

int main(void)
{
    char str[STR_NMAX] = "";
    fgets(str, sizeof(str), stdin);
    size_t n = strlen(str);
    if (n == 0)
    {
        printf("NO");
        return 0;
    }
    if (str[n - 1] == '\n')
        str[n - 1] = '\0';
    else
        return STRING_LENGHT_ERROR;
    char arr[STR_NMAX][WORD_NMAX];
    size_t arrlen = 0;
    if (get_array_of_words(arr, &arrlen, str) == 1)
        return WORD_LENGHT_ERROR;
    if (arrlen != 3)
    {
        printf("NO");
        return 0;
    }
    for (size_t i = 0; i < strlen(arr[1]); i++)
        arr[1][i] = tolower(arr[1][i]);
    if (!is_month_correct(arr[1]))
    {
        printf("NO");
        return 0;
    }
    for (size_t i = 0; i < strlen(arr[2]); i++)
        if (!isdigit((int) arr[2][i]))
        {
            printf("NO");
            return 0;
        }
    if (!is_date_correct(arr))
    {
        printf("NO");
        return 0;
    }
    printf("YES");
}
