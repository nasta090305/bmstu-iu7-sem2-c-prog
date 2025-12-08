#include "associative_array.h"
#include <check.h>
#include <stdlib.h>

START_TEST(insert_invalid)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    rc = assoc_array_insert(arr, NULL, 1);
    ck_assert_int_eq(rc, ASSOC_ARRAY_INVALID_PARAM);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(insert_same_key)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    rc = assoc_array_insert(arr, "string", 3);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    rc = assoc_array_insert(arr, "string", 5);
    ck_assert_int_eq(rc, ASSOC_ARRAY_KEY_EXISTS);
    assoc_array_destroy(&arr);
}
END_TEST

START_TEST(insert_ok)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    rc = assoc_array_insert(arr, "string", 1);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    assoc_array_destroy(&arr);
}

Suite *insert_suite(void)
{
    Suite *s;
    TCase *tc;
    s = suite_create("insert");
    tc = tcase_create("tests");
    tcase_add_test(tc, insert_same_key);
    tcase_add_test(tc, insert_invalid);
    tcase_add_test(tc, insert_ok);

    suite_add_tcase(s, tc);

    return s;
}

START_TEST(find_mid)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    int *num = NULL;
    int res = 2;
    rc = assoc_array_find(arr, "string2", &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

START_TEST(find_first)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    int *num = NULL;
    int res = 1;
    rc = assoc_array_find(arr, "string1", &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

START_TEST(find_not_found)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    int *num = NULL;
    rc = assoc_array_find(arr, "string", &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_NOT_FOUND);
    assoc_array_destroy(&arr);
}

START_TEST(find_only)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    int *num = NULL;
    int res = 1;
    rc = assoc_array_find(arr, "string1", &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

Suite *find_suite(void)
{
    Suite *s;
    TCase *tc;
    s = suite_create("find");
    tc = tcase_create("tests");
    tcase_add_test(tc, find_only);
    tcase_add_test(tc, find_mid);
    tcase_add_test(tc, find_not_found);
    tcase_add_test(tc, find_first);

    suite_add_tcase(s, tc);

    return s;
}

START_TEST(remove_mid)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    assoc_array_t res = assoc_array_create();
    assoc_array_insert(res, "string1", 1);
    assoc_array_insert(res, "string3", 3);
    rc = assoc_array_remove(arr, "string2");
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(EXIT_SUCCESS, assoc_array_cmp(res, arr));
    assoc_array_destroy(&arr);
    assoc_array_destroy(&res);
}

START_TEST(remove_first)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    assoc_array_t res = assoc_array_create();
    assoc_array_insert(res, "string2", 2);
    assoc_array_insert(res, "string3", 3);
    rc = assoc_array_remove(arr, "string1");
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(EXIT_SUCCESS, assoc_array_cmp(res, arr));
    assoc_array_destroy(&arr);
    assoc_array_destroy(&res);
}

START_TEST(remove_last)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    assoc_array_t res = assoc_array_create();
    assoc_array_insert(res, "string1", 1);
    assoc_array_insert(res, "string2", 2);
    rc = assoc_array_remove(arr, "string3");
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(EXIT_SUCCESS, assoc_array_cmp(res, arr));
    assoc_array_destroy(&arr);
    assoc_array_destroy(&res);
}

START_TEST(remove_only)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_t res = assoc_array_create();
    rc = assoc_array_remove(arr, "string1");
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(EXIT_SUCCESS, assoc_array_cmp(res, arr));
    assoc_array_destroy(&arr);
    assoc_array_destroy(&res);
}

Suite *remove_suite(void)
{
    Suite *s;
    TCase *tc;
    s = suite_create("remove");
    tc = tcase_create("tests");
    tcase_add_test(tc, remove_only);
    tcase_add_test(tc, remove_mid);
    tcase_add_test(tc, remove_first);
    tcase_add_test(tc, remove_last);

    suite_add_tcase(s, tc);

    return s;
}

START_TEST(min_only)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    int *num = NULL;
    int res = 1;
    rc = assoc_array_min(arr, &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

START_TEST(min_first)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string3", 3);
    int *num = NULL;
    int res = 1;
    rc = assoc_array_min(arr, &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

START_TEST(min_mid)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string1", 1);
    assoc_array_insert(arr, "string3", 3);
    int *num = NULL;
    int res = 1;
    rc = assoc_array_min(arr, &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

START_TEST(min_last)
{
    int rc;
    assoc_array_t arr = assoc_array_create();
    assoc_array_insert(arr, "string3", 1);
    assoc_array_insert(arr, "string2", 2);
    assoc_array_insert(arr, "string1", 3);
    int *num = NULL;
    int res = 3;
    rc = assoc_array_min(arr, &num);
    ck_assert_int_eq(rc, ASSOC_ARRAY_OK);
    ck_assert_int_eq(res, *num);
    assoc_array_destroy(&arr);
}

Suite *min_suite(void)
{
    Suite *s;
    TCase *tc;
    s = suite_create("min");
    tc = tcase_create("tests");
    tcase_add_test(tc, min_only);
    tcase_add_test(tc, min_mid);
    tcase_add_test(tc, min_last);
    tcase_add_test(tc, min_first);

    suite_add_tcase(s, tc);

    return s;
}

int main()
{
    int number_failed = 0;
    SRunner *sr;
    sr = srunner_create(insert_suite());
    srunner_add_suite(sr, find_suite());
    srunner_add_suite(sr, remove_suite());
    srunner_add_suite(sr, min_suite());

    srunner_run_all(sr, CK_VERBOSE);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
