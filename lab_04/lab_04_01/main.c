#include "my_string.h"

int main(void)
{
    int rc = 0;

    // Task 1
    {
        char str[] = "Hello, world!";
        char sym[] = "Hello";
        if (my_strpbrk(str, sym) != strpbrk(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = ",";
        if (my_strpbrk(str, sym) != strpbrk(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "!";
        if (my_strpbrk(str, sym) != strpbrk(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "-.";
        if (my_strpbrk(str, sym) != strpbrk(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "\0";
        if (my_strpbrk(str, sym) != strpbrk(str, sym))
            rc++;
    }
    
    // Task 2
    {
        char str[] = "Hello, world!";
        char sym[] = "Helo";
        if (my_strspn(str, sym) != strspn(str, sym))
            rc++;
    }
    {
        char str[] = "Hello, world!";
        char sym[] = ".12";
        if (my_strspn(str, sym) != strspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "ide";
        if (my_strspn(str, sym) != strspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "\0";
        if (my_strspn(str, sym) != strspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "Helo, wrd!";
        if (my_strspn(str, sym) != strspn(str, sym))
            rc++;
    }

    //Task 3
    {
        char str[] = "Hello, world!";
        char sym[] = "Helo, wrd!";
        if (my_strcspn(str, sym) != strcspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "-2;1";
        if (my_strcspn(str, sym) != strcspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "/0";
        if (my_strcspn(str, sym) != strcspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = ",!lqe";
        if (my_strcspn(str, sym) != strcspn(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym[] = "llask";
        if (my_strcspn(str, sym) != strcspn(str, sym))
            rc++;
    }

    //Task 4
    {
        char str[] = "Hello, world!";
        char sym = 'H';
        if (my_strchr(str, sym) != strchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = '!';
        if (my_strchr(str, sym) != strchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = '\0';
        if (my_strchr(str, sym) != strchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = '-';
        if (my_strchr(str, sym) != strchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = 'l';
        if (my_strchr(str, sym) != strchr(str, sym))
            rc++;
    }

    //Task 5
    {
        char str[] = "Hello, world!";
        char sym = 'H';
        if (my_strrchr(str, sym) != strrchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = '!';
        if (my_strrchr(str, sym) != strrchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = '\0';
        if (my_strrchr(str, sym) != strrchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = '-';
        if (my_strrchr(str, sym) != strrchr(str, sym))
            rc++;
    }

    {
        char str[] = "Hello, world!";
        char sym = 'l';
        if (my_strrchr(str, sym) != strrchr(str, sym))
            rc++;
    }
    printf("%d", rc);
}
