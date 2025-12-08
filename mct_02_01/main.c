#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <inttypes.h>

#define WORD_NMAX 6

#pragma pack(push, 1)
typedef struct
{
    char surname[WORD_NMAX];
    uint32_t height;
} student_t;
#pragma pack(pop)

int get_by_pos(student_t *student, FILE *f, int id)
{
    fseek(f, id * sizeof(student_t), SEEK_SET);
    if (fread(student, sizeof(student_t), 1, f) != 1)
        return 1;
    return 0;
}

int put_by_pos(FILE *f, int id, student_t student)
{
    fseek(f, id * sizeof(student_t), SEEK_SET);
    if (fwrite(&student, sizeof(student_t), 1, f) != 1)
        return 1;
    return 0;
}

int amount_of_students(FILE *f)
{
    int cur_pos = ftell(f);
    fseek(f, 0, SEEK_END);
    if (ftell(f) % sizeof(student_t) != 0 || ftell(f) == 0)
        return -1;
    int n = ftell(f) / sizeof(student_t);
    fseek(f, cur_pos, SEEK_SET);
    return n;
}

int print_file(FILE *f)
{
    student_t student;
    int n = amount_of_students(f);
    if (n <= 0)
        return 1;
    for (int i = 0; i < n; i++)
    {
        if (get_by_pos(&student, f, i) == 1)
            return 1;
        printf("%s %"PRIu32"\n", student.surname, student.height);
    }
    return 0;
}

int add_in_the_end(FILE *f, student_t student)
{
    int n = amount_of_students(f);
    if (n <= 0)
        return 1;
    if (put_by_pos(f, n, student) == 1)
        return 1;
    return 0;
}

int del_by_pos(FILE *f, int id)
{
    student_t student;
    int n = amount_of_students(f);
    if (n <= 0)
        return 1;
    for (int i = id + 1; i < n; i++)
    {
        if (get_by_pos(&student, f, i) == 0)
            return 1;
        if (put_by_pos(f, i - 1, student) == 1)
            return 1;
	}
    ftruncate(fileno(f), (n - 1) * sizeof(student_t));
    return 0;
}

int delete_less_than_average(FILE *f)
{
    double avg;
    student_t student;
    int n = amount_of_students(f);
    if (n <= 0)
        return 1;
    for (int i = 0; i < n; i++)
    {
        if (get_by_pos(&student, f, i) == 1)
            return 1;
        avg += student.height / n;
    }
    for (int i = 0; i < n; i++)
    {
        if (get_by_pos(&student, f, i) != 0)
            return 1;
        if (student.height < avg)
            if (del_by_pos(f, i) != 0)
                return 1;
    }
    return 0;
}

int bubble_sort(FILE *f)
{
    student_t student1, student2;
    int n = amount_of_students(f);
    if (n <= 0)
        return 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            if (get_by_pos(&student1, f, j) != 0)
                return 1;
            if (get_by_pos(&student2, f, j + 1) != 0)
                return 1;
            if (student1.height > student2.height)
            {
                if (put_by_pos(f, j, student2) == 1)
                    return 1;
                if (put_by_pos(f, j + 1, student1) == 1)
                    return 1;
            }
        }
    return 0;
}