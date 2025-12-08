#include "my_string.h"

char *my_strpbrk(const char *str, const char *sym)
{
    for (size_t i = 0; *(str + i) != '\0'; i++)
        for (size_t j = 0; *(sym + j) != '\0'; j++)
            if (*(str + i) == *(sym + j))
                return (char *)(str + i);
    return NULL;
}

size_t my_strspn(const char *str, const char *sym)
{
    size_t res = 0;
    for (size_t i = 0; *(str + i) != '\0'; i++)
    {
        int isnt_in_syms = 1;
        for (size_t j = 0; *(sym + j) != '\0'; j++)
            if (*(str + i) == *(sym + j))
            {
                res++;
                isnt_in_syms = 0;
            }
        if (isnt_in_syms)
            return res;
    }
    return res;   
}

size_t my_strcspn(const char *str, const char *sym)
{
    size_t res = 0;
    for (size_t i = 0; *(str + i) != '\0'; i++)
    {
        for (size_t j = 0; *(sym + j) != '\0'; j++)
            if (*(str + i) == *(sym + j))
                return res;
        res++;
    }
    return res;
}

char *my_strchr(const char *str, int sym)
{
    if (sym == '\0')
        return (char *)str + strlen(str);
    for (size_t i = 0; *(str + i) != '\0'; i++)
        if (*(str + i) == sym)
            return (char *)(str + i);
    return NULL;
}

char *my_strrchr(const char *str, int sym)
{
    if (sym == '\0')
        return (char *)str + strlen(str);
    char *res = NULL;
    for (size_t i = 0; *(str + i) != '\0'; i++)
        if (*(str + i) == sym)
            res = (char *)str + i;
    return res;
}
