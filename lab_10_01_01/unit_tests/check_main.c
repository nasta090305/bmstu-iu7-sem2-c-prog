#include "unit_tests.h"
#include "list.h"
#include "string.h"

#define _GNU_SOURCE

START_TEST(pop_back_many_els)
{
    item_t src[3] = {{.price = 100, .product = "aaa"}, {.price = 200, .product = "bbb"}, {.price = 300, .product = "ccc"}};
    item_t res[2] = {{.price = 100, .product = "aaa"}, {.price = 200, .product = "bbb"}};
    node_t *my_head = create_list(src, 3);
    node_t *res_head = create_list(res, 2);
    // print_list(my_head, stdout);
    pop_back(&my_head);
    // printf("------------------\n");
    // print_list(my_head, stdout);
    node_t *my_cur = my_head;
    node_t *cur = res_head;
    for (; cur != NULL && my_cur != NULL; cur = cur->next, my_cur = my_cur->next)
    {
        ck_assert_int_eq(((item_t *)my_cur->data)->price, ((item_t *)cur->data)->price);
        ck_assert_str_eq(((item_t *)my_cur->data)->product, ((item_t *)cur->data)->product);
    }
    if (cur || my_cur)
        ck_assert_int_eq(1, 0);
    free_list(res_head);
    free_list(my_head);
}
END_TEST

START_TEST(pop_back_only)
{
    item_t src[1] = {{.price = 100, .product = "aaa"}};
    node_t *my_head = create_list(src, 1);
    node_t *res_head = NULL;
    pop_back(&my_head);
    node_t *my_cur = my_head;
    node_t *cur = res_head;
    for (; cur != NULL && my_cur != NULL; cur = cur->next, my_cur = my_cur->next)
    {
        ck_assert_int_eq(((item_t *)my_cur->data)->price, ((item_t *)cur->data)->price);
        ck_assert_str_eq(((item_t *)my_cur->data)->product, ((item_t *)cur->data)->product);
    }
    if (cur || my_cur)
        ck_assert_int_eq(1, 0);
    free_list(res_head);
    free_list(my_head);
}
END_TEST

Suite *pop_back_suite(void)
{
    Suite *s;
    TCase *tc;

    s = suite_create("pop_back");
    
    tc = tcase_create("tests");

    tcase_add_test(tc, pop_back_many_els);
    tcase_add_test(tc, pop_back_only);

    suite_add_tcase(s, tc);
    return s;
}

START_TEST(pop_front_many_els)
{
    item_t src[3] = {{.price = 100, .product = "aaa"}, {.price = 200, .product = "bbb"}, {.price = 300, .product = "ccc"}};
    item_t res[2] = {{.price = 200, .product = "bbb"}, {.price = 300, .product = "ccc"}};
    node_t *my_head = create_list(src, 3);
    node_t *res_head = create_list(res, 2);
    pop_front(&my_head);
    node_t *my_cur = my_head;
    node_t *cur = res_head;
    for (; cur != NULL && my_cur != NULL; cur = cur->next, my_cur = my_cur->next)
    {
        ck_assert_int_eq(((item_t *)my_cur->data)->price, ((item_t *)cur->data)->price);
        ck_assert_str_eq(((item_t *)my_cur->data)->product, ((item_t *)cur->data)->product);
    }
    if (cur || my_cur)
        ck_assert_int_eq(1, 0);
    free_list(res_head);
    free_list(my_head);
}
END_TEST

START_TEST(pop_front_only)
{
    item_t src[1] = {{.price = 100, .product = "aaa"}};
    node_t *my_head = create_list(src, 1);
    node_t *res_head = NULL;
    pop_front(&my_head);
    node_t *my_cur = my_head;
    node_t *cur = res_head;
    for (; cur != NULL && my_cur != NULL; cur = cur->next, my_cur = my_cur->next)
    {
        ck_assert_int_eq(((item_t *)my_cur->data)->price, ((item_t *)cur->data)->price);
        ck_assert_str_eq(((item_t *)my_cur->data)->product, ((item_t *)cur->data)->product);
    }
    if (cur || my_cur)
        ck_assert_int_eq(1, 0);
    free_list(res_head);
    free_list(my_head);
}
END_TEST

Suite *pop_front_suite(void)
{
    Suite *s;
    TCase *tc;

    s = suite_create("pop_front");
    
    tc = tcase_create("tests");

    tcase_add_test(tc, pop_front_many_els);
    tcase_add_test(tc, pop_front_only);

    suite_add_tcase(s, tc);
    return s;
}

int main(void)
{
    int no_failed = 0;
    Suite *s = pop_back_suite();

    SRunner *runner = srunner_create(s);
    srunner_add_suite(runner, pop_front_suite());

    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);
    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}