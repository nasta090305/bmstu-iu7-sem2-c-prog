#include "unit_tests.h"
#include "process.h"

START_TEST(test_key_usual_arr)
{
    int src[] = {3, 3, 1, 4, 2, 5};
    int res[] = {4, 2};
    int *new_arr_pb = NULL;
    int *new_arr_pe = NULL;
    int len_src = sizeof(src) / sizeof(int);
    int rc = key(src, src + len_src, &new_arr_pb, &new_arr_pe);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_mem_eq(res, new_arr_pb, new_arr_pe - new_arr_pb);
    free(new_arr_pb);
}
END_TEST

START_TEST(test_key_max_before_min)
{
    int src[] = {3, 3, 5, 4, 2, 1};
    int res[] = {4, 2};
    int *new_arr_pb = NULL;
    int *new_arr_pe = NULL;
    int len_src = sizeof(src) / sizeof(int);
    int rc = key(src, src + len_src, &new_arr_pb, &new_arr_pe);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_mem_eq(res, new_arr_pb, new_arr_pe - new_arr_pb);
    free(new_arr_pb);
}
END_TEST

START_TEST(test_key_len_1)
{
    int src[] = {4, 3, 6, 4, 1, 2, 3};
    int res[] = {4};
    int *new_arr_pb = NULL;
    int *new_arr_pe = NULL;
    int len_src = sizeof(src) / sizeof(int);
    int rc = key(src, src + len_src, &new_arr_pb, &new_arr_pe);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_mem_eq(res, new_arr_pb, new_arr_pe - new_arr_pb);
    free(new_arr_pb);
}
END_TEST

START_TEST(test_key_all)
{
    int src[] = {1, 2, 3, 4, 5, 6};
    int res[] = {2, 3, 4, 5};
    int *new_arr_pb = NULL;
    int *new_arr_pe = NULL;
    int len_src = sizeof(src) / sizeof(int);
    int rc = key(src, src + len_src, &new_arr_pb, &new_arr_pe);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_mem_eq(res, new_arr_pb, new_arr_pe - new_arr_pb);
    free(new_arr_pb);
}
END_TEST

START_TEST(test_key_zero)
{
    int src[] = {4, 3, 1, 5, 4, 3};
    int *new_arr_pb = NULL;
    int *new_arr_pe = NULL;
    int len_src = sizeof(src) / sizeof(int);
    int rc = key(src, src + len_src, &new_arr_pb, &new_arr_pe);
    ck_assert_int_eq(rc, EMPTY_ARRAY_ERROR);
}
END_TEST

START_TEST(test_key_error)
{
    int src[] = {4, 3, 1, 5, 4, 3};
    int *new_arr_pb = NULL;
    int *new_arr_pe = NULL;
    int len_src = sizeof(src) / sizeof(int);
    int rc = key(src + len_src, src, &new_arr_pb, &new_arr_pe);
    ck_assert_int_eq(rc, EXIT_FAILURE);
}
END_TEST

Suite *key_suite(void)
{
    Suite *s;
    TCase *tc_pos;
    TCase *tc_neg;

    s = suite_create("key");
    
    tc_pos = tcase_create("positives");

    tcase_add_test(tc_pos, test_key_usual_arr);
    tcase_add_test(tc_pos, test_key_max_before_min);
    tcase_add_test(tc_pos, test_key_len_1);
    tcase_add_test(tc_pos, test_key_all);

    suite_add_tcase(s, tc_pos);
    
    tc_neg = tcase_create("negatives");

    tcase_add_test(tc_neg, test_key_error);
    tcase_add_test(tc_neg, test_key_zero);

    suite_add_tcase(s, tc_neg);
    return s;
}