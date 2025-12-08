#include "unit_tests.h"
#include "process.h"

START_TEST(test_mysort_usual)
{
    int src[] = {4, 2, 5, 3, 1, 6};
    int res[] = {1, 2, 3, 4, 5, 6};
    int len_src = sizeof(src) / sizeof(int);
    mysort(src, len_src, sizeof(int), comparator_for_int);
    ck_assert_mem_eq(src, res, sizeof(src));
}
END_TEST

START_TEST(test_mysort_reverse)
{
    int src[] = {6, 5, 4, 3, 2, 1};
    int res[] = {1, 2, 3, 4, 5, 6};
    int len_src = sizeof(src) / sizeof(int);
    mysort(src, len_src, sizeof(int), comparator_for_int);
    ck_assert_mem_eq(src, res, sizeof(src));
}
END_TEST

START_TEST(test_mysort_sorted)
{
    int src[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int res[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int len_src = sizeof(src) / sizeof(int);
    mysort(src, len_src, sizeof(int), comparator_for_int);
    ck_assert_mem_eq(src, res, sizeof(src));
}
END_TEST

START_TEST(test_mysort_one_el)
{
    int src[] = {4};
    int res[] = {4};
    int len_src = sizeof(src) / sizeof(int);
    mysort(src, len_src, sizeof(int), comparator_for_int);
    ck_assert_mem_eq(src, res, sizeof(src));
}
END_TEST

START_TEST(test_mysort_equils)
{
    int src[] = {4, 4, 4, 4, 4, 4};
    int res[] = {4, 4, 4, 4, 4, 4};
    int len_src = sizeof(src) / sizeof(int);
    mysort(src, len_src, sizeof(int), comparator_for_int);
    ck_assert_mem_eq(src, res, sizeof(src));
}
END_TEST

START_TEST(test_mysort_negs)
{
    int src[] = {-2, 8, 1, 5, -3, -5};
    int res[] = {-5, -3, -2, 1, 5, 8};
    int len_src = sizeof(src) / sizeof(int);
    mysort(src, len_src, sizeof(int), comparator_for_int);
    ck_assert_mem_eq(src, res, sizeof(src));
}
END_TEST

Suite *mysort_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("mysort");
    
    tc_pos = tcase_create("positives");

    tcase_add_test(tc_pos, test_mysort_usual);
    tcase_add_test(tc_pos, test_mysort_reverse);
    tcase_add_test(tc_pos, test_mysort_sorted);
    tcase_add_test(tc_pos, test_mysort_one_el);
    tcase_add_test(tc_pos, test_mysort_equils);
    tcase_add_test(tc_pos, test_mysort_negs);

    suite_add_tcase(s, tc_pos);
    return s;
}