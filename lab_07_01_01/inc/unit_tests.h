#ifndef UNIT_TESTS_H
#define UNIT_TESTS_H
#include <check.h>
#define EMPTY_ARRAY_ERROR 4

Suite *get_new_arr_len_suite(void);
Suite *key_suite(void);
Suite *mysort_suite(void);

#endif