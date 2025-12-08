#include "my_string.h"

int is_in_arr(char arr[][WORD_NMAX], size_t arrlen, char *str)
{
    for (size_t i = 0; i < arrlen; i++)
        if (strncmp(str, arr[i], sizeof(arr[i])) == 0)
            return 1;
    return 0;
}

int get_array_of_words(char arr[][WORD_NMAX], size_t *parrlen, char *str)
{
    char temp[WORD_NMAX] = "";
    for (size_t i = 0; *(str + i) != '\0'; i++)
    {
        if (strchr(" \t\n\r,;:-.!?", *(str + i)) != NULL)
        {
            if (strlen(temp) != 0 && !is_in_arr(arr, *parrlen, temp))
            {
                strcpy(arr[*parrlen], temp);
                (*parrlen)++;      
            }
            temp[0] = '\0';     
        }
        else
        {
            if (strlen(temp) != WORD_NMAX - 1)
            {
                temp[strlen(temp) + 1] = '\0';
                temp[strlen(temp)] = *(str + i); 
            }
            else
                return 1;
        }
    }
    if (strlen(temp) != 0 && !is_in_arr(arr, *parrlen, temp))
    {
        strncpy(arr[*parrlen], temp, sizeof(arr[*parrlen]));
        (*parrlen)++;      
    }
    return 0;
}

void sort_str(char arr[][WORD_NMAX], size_t arrlen)
{
    for (size_t i = 0; i < arrlen - 1; i++)
        for (size_t j = 0; j < arrlen - 1; j++)
            if (strncmp(arr[j], arr[j + 1], WORD_NMAX) > 0)
            {
                char temp1[WORD_NMAX] = "";
                char temp2[WORD_NMAX] = "";
                strncpy(temp1, arr[j], sizeof(arr[j]));
                strncpy(temp2, arr[j + 1], sizeof(arr[j + 1]));
                strncpy(arr[j], temp2, sizeof(arr[j + 1]));
                strncpy(arr[j + 1], temp1, sizeof(arr[j]));
            }
}
