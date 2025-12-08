#include "unit_tests.h"
#include "polinomial.h"

START_TEST(one_el)
{
    node_t *polin = calloc(1, sizeof(node_t));
    polin->dg = 2;
    polin->coef = 2;
    int a = 3;
    int res = 18;
    int my_res = value(polin, a);
    ck_assert_int_eq(res, my_res);
    free_polinom(&polin);
}
END_TEST

START_TEST(several_el)
{
    node_t *polin = create_node(2, 1);
    polin->next = create_node(3, 0);
    int a = 5;
    int res = 13;
    int my_res = value(polin, a);
    ck_assert_int_eq(res, my_res);
    free_polinom(&polin);
}
END_TEST

Suite *val_suite(void)
{
    Suite *s;
    TCase *tc;

    s = suite_create("val");
    
    tc = tcase_create("tests");

    tcase_add_test(tc, one_el);
    tcase_add_test(tc, several_el);

    suite_add_tcase(s, tc);
    return s;
}

START_TEST(no_evens)
{
    node_t *polin = create_node(2, 5);
    polin->next = create_node(3, 3);
    polin->next->next = create_node(4, 1);
    node_t *res_odd = create_node(2, 5);
    res_odd->next = create_node(3, 3);
    res_odd->next->next = create_node(4, 1);
    node_t *res_even = NULL;
    node_t *my_odd = NULL;
    node_t *my_even = NULL;
    divide(&polin, &my_even, &my_odd);
    node_t *cur1 = my_odd;
    node_t *cur2 = res_odd;
    while (cur1 && cur2)
    {
        ck_assert_int_eq(cur1->coef, cur2->coef);
        ck_assert_int_eq(cur1->dg, cur2->dg);
        cur1 = cur1->next;
        cur2 = cur2->next;
    }
    if (cur1 || cur2)
        ck_assert_int_eq(0, 1);
    cur1 = my_even;
    cur2 = res_even;
    while (cur1 && cur2)
    {
        ck_assert_int_eq(cur1->coef, cur2->coef);
        ck_assert_int_eq(cur1->dg, cur2->dg);
        cur1 = cur1->next;
        cur2 = cur2->next;
    }
    if (cur1 || cur2)
        ck_assert_int_eq(0, 1);
    free_polinom(&polin);
    free_polinom(&my_even);
    free_polinom(&my_odd);
    free_polinom(&res_odd);
    free_polinom(&res_even);
}
END_TEST

START_TEST(usual)
{
    node_t *polin = create_node(2, 5);
    polin->next = create_node(3, 2);
    polin->next->next = create_node(4, 1);
    node_t *res_odd = create_node(2, 5);
    res_odd->next = create_node(4, 1);
    node_t *res_even = create_node(3, 2);
    node_t *my_odd = NULL;
    node_t *my_even = NULL;
    divide(&polin, &my_even, &my_odd);
    node_t *cur1 = my_odd;
    node_t *cur2 = res_odd;
    while (cur1 && cur2)
    {
        ck_assert_int_eq(cur1->coef, cur2->coef);
        ck_assert_int_eq(cur1->dg, cur2->dg);
        cur1 = cur1->next;
        cur2 = cur2->next;
    }
    if (cur1 || cur2)
        ck_assert_int_eq(0, 1);
    cur1 = my_even;
    cur2 = res_even;
    while (cur1 && cur2)
    {
        ck_assert_int_eq(cur1->coef, cur2->coef);
        ck_assert_int_eq(cur1->dg, cur2->dg);
        cur1 = cur1->next;
        cur2 = cur2->next;
    }
    if (cur1 || cur2)
        ck_assert_int_eq(0, 1);
    free_polinom(&polin);
    free_polinom(&my_even);
    free_polinom(&my_odd);
    free_polinom(&res_odd);
    free_polinom(&res_even);
}
END_TEST

Suite *dvd_suite(void)
{
    Suite *s;
    TCase *tc;

    s = suite_create("dvd");
    
    tc = tcase_create("tests");

    tcase_add_test(tc, no_evens);
    tcase_add_test(tc, usual);

    suite_add_tcase(s, tc);
    return s;
}

START_TEST(ddx_one_el)
{
    node_t *polin = create_node(2, 1);
    node_t *res = create_node(2, 0);
    derivative(&polin);
    node_t *cur1 = polin;
    node_t *cur2 = res;
    while (cur1 && cur2)
    {
        ck_assert_int_eq(cur1->coef, cur2->coef);
        ck_assert_int_eq(cur1->dg, cur2->dg);
        cur1 = cur1->next;
        cur2 = cur2->next;
    }
    if (cur1 || cur2)
        ck_assert_int_eq(0, 1);
    free_polinom(&polin);
    free_polinom(&res);
}
END_TEST

START_TEST(ddx_last_to_null)
{
    node_t *polin = create_node(3, 2);
    polin->next = create_node(2, 0);
    node_t *res = create_node(6, 1);
    derivative(&polin);
    node_t *cur1 = polin;
    node_t *cur2 = res;
    while (cur1 && cur2)
    {
        ck_assert_int_eq(cur1->coef, cur2->coef);
        ck_assert_int_eq(cur1->dg, cur2->dg);
        cur1 = cur1->next;
        cur2 = cur2->next;
    }
    if (cur1 || cur2)
        ck_assert_int_eq(0, 1);
    free_polinom(&polin);
    free_polinom(&res);
}
END_TEST

Suite *ddx_suite(void)
{
    Suite *s;
    TCase *tc;

    s = suite_create("ddx");
    
    tc = tcase_create("tests");

    tcase_add_test(tc, ddx_one_el);
    tcase_add_test(tc, ddx_last_to_null);

    suite_add_tcase(s, tc);
    return s;
}

int main(void)
{
    int no_failed = 0;
    Suite *s1 = val_suite();

    SRunner *runner1 = srunner_create(s1);

    srunner_run_all(runner1, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner1);
    srunner_free(runner1);

    Suite *s2 = dvd_suite();

    SRunner *runner2 = srunner_create(s2);

    srunner_run_all(runner2, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner2);
    srunner_free(runner2);

    Suite *s3 = ddx_suite();

    SRunner *runner3 = srunner_create(s3);

    srunner_run_all(runner3, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner3);
    srunner_free(runner3);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}