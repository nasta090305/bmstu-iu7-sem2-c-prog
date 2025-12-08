#include "my_string.h"

int get_array_of_words(char arr[][WORD_NMAX], size_t *parrlen, char *str)
{
    char *word;
    char sep[WORD_NMAX] = " \n\t\r";
    word = strtok(str, sep);
    while (word != NULL)
    {
        if (strlen(word) >= WORD_NMAX)
            return 1;
        strcpy(arr[*parrlen], word);
        (*parrlen)++;
        word = strtok(NULL, sep);
    }
    return 0;
}

int is_in_arr(char arr[][WORD_NMAX], size_t arrlen, char *str)
{
    for (size_t i = 0; i < arrlen; i++)
        if (strcmp(str, arr[i]) == 0)
            return 1;
    return 0;
}

int is_month_correct(char *month)
{
    char months[][WORD_NMAX] = { "january", "february", "march", "april", "may", "june", "july", "august", "september", "october", "november", "december" };
    if (is_in_arr(months, 12, month))
        return 1;
    return 0;
}

int is_leap_year(int year)
{
    if (year % 400 == 0) 
        return 1;
    if (year % 100 == 0)
        return 0;
    if (year % 4 == 0)
        return 1;
    return 0;
}

int is_date_correct(char arr[][WORD_NMAX])
{
    for (size_t i = 0; i < strlen(arr[0]); i++)
        if (!isdigit((int) arr[0][i]))
            return 0;
    char short_months[][WORD_NMAX] = { "april", "june", "september", "november" };
    int date = atoi(arr[0]);
    if (date > 31 || date <= 0)
        return 0;
    if (is_in_arr(short_months, 4, arr[1]))
        if (date > 30)
            return 0;
    if (strcmp("february", arr[1]) == 0)
    {
        int year = atoi(arr[2]);
        if (date > 29)
            return 0;
        if (!is_leap_year(year))
            if (date > 28)
                return 0;
    }
    return 1;
}
