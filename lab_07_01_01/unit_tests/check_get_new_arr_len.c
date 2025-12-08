#include "unit_tests.h"
#include "process.h"

START_TEST(test_get_new_arr_len_usual_arr)
{
    int id_min = 0;
    int id_max = 0;
    int n;
    int res = 2;
    int arr[] = {3, 3, 1, 3, 4, 5};
    get_new_arr_len(&n, &id_min, &id_max, arr, arr + 6);
    ck_assert_int_eq(n, res);
}
END_TEST

START_TEST(test_get_new_arr_len_zero)
{
    int id_min = 0;
    int id_max = 0;
    int n;
    int res = 0;
    int arr[] = {3, 3, 1, 5};
    get_new_arr_len(&n, &id_min, &id_max, arr, arr + 4);
    ck_assert_int_eq(n, res);
}
END_TEST

START_TEST(test_get_new_arr_len_max_before_min)
{
    int id_min = 0;
    int id_max = 0;
    int n;
    int res = 3;
    int arr[] = {3, 3, 5, 3, 4, 2, 1};
    get_new_arr_len(&n, &id_min, &id_max, arr, arr + 7);
    ck_assert_int_eq(n, res);
}
END_TEST

START_TEST(test_get_new_arr_len_1)
{
    int id_min = 0;
    int id_max = 0;
    int n;
    int res = 1;
    int arr[] = {3, 3, 5, 3, 1};
    get_new_arr_len(&n, &id_min, &id_max, arr, arr + 5);
    ck_assert_int_eq(n, res);
}
END_TEST

START_TEST(test_get_new_arr_len_all)
{
    int id_min = 0;
    int id_max = 0;
    int n;
    int res = 3;
    int arr[] = {1, 2, 3, 4, 5};
    get_new_arr_len(&n, &id_min, &id_max, arr, arr + 5);
    ck_assert_int_eq(n, res);
}
END_TEST

Suite *get_new_arr_len_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("get_new_arr_len");
    
    tc_pos = tcase_create("positives");

    tcase_add_test(tc_pos, test_get_new_arr_len_usual_arr);
    tcase_add_test(tc_pos, test_get_new_arr_len_zero);
    tcase_add_test(tc_pos, test_get_new_arr_len_max_before_min);
    tcase_add_test(tc_pos, test_get_new_arr_len_1);
    tcase_add_test(tc_pos, test_get_new_arr_len_all);

    suite_add_tcase(s, tc_pos);

    return s;
}
