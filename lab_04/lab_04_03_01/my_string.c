#include "my_string.h"

int get_array_of_words(char arr[][WORD_NMAX], size_t *parrlen, char *str)
{
    char *word;
    char sep[WORD_NMAX] = ",;:-.!? \n\t";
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

void process_word(char *res, char *word)
{
    for (size_t i = 0; i < strlen(word); i++)
        if (strchr(word, word[i]) == &word[i])
        {
            size_t n = strlen(res);
            res[n] = word[i];
            res[n + 1] = '\0';
        }
}

void get_new_string(char *res, char arr[][WORD_NMAX], size_t *parrlen)
{
    char *last_word = arr[*parrlen - 1];
    char processed_cur_word[WORD_NMAX] = "";
    char cur_word[WORD_NMAX] = "";
    for (size_t i = *parrlen - 1; i > 0; i--)
    {
        strcpy(cur_word, arr[i]);
        strcpy(processed_cur_word, "");
        if (strcmp(cur_word, last_word) != 0)
        {
            process_word(processed_cur_word, cur_word);
            strcat(res, processed_cur_word);
            strcat(res, " ");
        }
    }
    strcpy(processed_cur_word, "");    
    strcpy(cur_word, arr[0]);
    if (strcmp(cur_word, last_word) != 0)
    {
        process_word(processed_cur_word, cur_word);
        strcat(res, processed_cur_word);
    }    
}
