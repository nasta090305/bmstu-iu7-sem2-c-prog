#include "process.h"

int print_file(FILE *f)
{
    student_t student;
    for (int i = 0; i < amount_of_students(f); i++)
    {
        if (get_by_pos(&student, f, i) == 1)
            return 1;
        printf("%s %s %"PRIu32" %"PRIu32" %"PRIu32" %"PRIu32"\n", student.surname, student.name, student.marks[0], student.marks[1], student.marks[2], student.marks[3]);
    }
    return 0;
}

int amount_of_students(FILE *f)
{
    int cur_pos = ftell(f);
    fseek(f, 0, SEEK_END);
    int n = ftell(f) / sizeof(student_t);
    fseek(f, cur_pos, SEEK_SET);
    return n;
}

void from_bin_to_txt(FILE *f, char *name)
{
    char *name_of_txt = strtok(name, ".");
    strcat(name_of_txt, ".txt");
    FILE *b = fopen(name_of_txt, "wb");
    student_t student;
    for (int i = 0; i < amount_of_students(f); i++)
    {
        get_by_pos(&student, f, i);
        fprintf(b, "%s %s %"PRIu32" %"PRIu32" %"PRIu32" %"PRIu32"\n", student.surname, student.name, student.marks[0], student.marks[1], student.marks[2], student.marks[3]);
    }
    fclose(b);
}

void from_txt_to_bin(FILE *f, char *name)
{
    char *name_of_bin = strtok(name, ".");
    strcat(name_of_bin, ".bin");
    FILE *b = fopen(name_of_bin, "wb");
    student_t student;
    char str[sizeof(student_t)];
    while (! feof(f))
    {
        fgets(str, sizeof(student_t), f);
        strcpy(student.surname, strtok(str, " "));
        strcpy(student.name, strtok(NULL, " "));
        for (size_t i = 0; i < 4; i++)
            student.marks[i] = (uint32_t) atoi(strtok(NULL, " "));
        fwrite(student.surname, SURNAME_MAX, 1, b);
        fwrite(student.name, NAME_MAX, 1, b);
        for (size_t i = 0; i < 4; i++)
            fwrite(&student.marks[i], sizeof(uint32_t), 1, b);
    }
    fclose(b);
}

int get_by_pos(student_t *student, FILE *f, int id)
{
    int cur_pos = ftell(f);
    fseek(f, id * sizeof(student_t), SEEK_SET);
    if (fread(student, sizeof(student_t), 1, f) != 1)
        return 1;
    fseek(f, cur_pos, SEEK_SET);
    return 0;
}

int put_by_pos(FILE *f, int id, student_t student)
{
    int cur_pos = ftell(f);
    fseek(f, id * sizeof(student_t), SEEK_SET);
    if (fwrite(&student, sizeof(student_t), 1, f) != 1)
        return 1;
    fseek(f, cur_pos, SEEK_SET);
    return 0;
}

int find_by_substring(FILE *output_file, FILE *input_file, char *substr)
{
    student_t student;
    for (int i = 0; i < amount_of_students(input_file); i++)
    {
        if (get_by_pos(&student, input_file, i) == 1)
            return 1;
        if (strstr(student.surname, substr) != NULL && strstr(student.surname, substr) == student.surname)
            if (fwrite(&student, sizeof(student_t), 1, output_file) != 1)
                return 1;
    }
    return 0;
}

double average_mark(FILE *f)
{
    student_t student;
    double sum = 0;
    for (int i = 0; i < amount_of_students(f); i++)
    {
        if (get_by_pos(&student, f, i) == 1)
            return -1;
        for (size_t j = 0; j < 4; j++)
            sum += student.marks[j];
    }
    return sum / (4 * amount_of_students(f));
}

int delete_by_pos(FILE *f, int id)
{
    int n = amount_of_students(f);
    student_t student;
    for (int i = id; i < amount_of_students(f) - 1; i++)
    {
        if (get_by_pos(&student, f, i + 1) == 1)
            return 1;
        if (put_by_pos(f, i, student) == 1)
            return 1;
    }
    return (-1) * ftruncate(fileno(f), (n - 1) * sizeof(student_t));
}

int delete_less_than_average(FILE *f)
{
    double avg = average_mark(f);
    if (avg < 0)
        return 1;
    student_t student;
    double avg_mark;
    for (int i = amount_of_students(f) - 1; i >= 0; i--)
    {
        avg_mark = 0;
        if (get_by_pos(&student, f, i) == 1)
            return 1;
        for (size_t j = 0; j < 4; j++)
            avg_mark += student.marks[j] / 4.0;
        if (avg_mark < avg)
            if (delete_by_pos(f, i) == 1)
                return 1;
    }
    return 0;
}

int bubble_sort(FILE *f)
{
    int n = amount_of_students(f);
    student_t student1, student2;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            if (get_by_pos(&student1, f, j) + get_by_pos(&student2, f, j + 1))
                return 1;
            if (strcmp(student1.surname, student2.surname) > 0 || (strcmp(student1.surname, student2.surname) == 0 && strcmp(student1.name, student2.name) > 0))
            {
                if (put_by_pos(f, j, student2) == 1)
                    return 1;
                if (put_by_pos(f, j + 1, student1) == 1)
                    return 1;
            }
        }
    return 0;
}