#include "unit_tests.h"
#include "matrix.h"

START_TEST(test_sum_square)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    double mtr2[][10] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    double exp[][10] = {{2, 4, 6}, {8, 10, 12}, {14, 16, 18}};
    matrix1.n = 3;
    matrix1.m = 3;
    matrix2.n = 3;
    matrix2.m = 3;
    expect.n = 3;
    expect.m = 3;
    result.n = 3;
    result.m = 3;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    sum_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_sum_square_one_is_null)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    double mtr2[][10] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    double exp[][10] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    matrix1.n = 3;
    matrix1.m = 3;
    matrix2.n = 3;
    matrix2.m = 3;
    expect.n = 3;
    expect.m = 3;
    result.n = 3;
    result.m = 3;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    sum_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_sum_square_both_are_null)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    double mtr2[][10] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    double exp[][10] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    matrix1.n = 3;
    matrix1.m = 3;
    matrix2.n = 3;
    matrix2.m = 3;
    expect.n = 3;
    expect.m = 3;
    result.n = 3;
    result.m = 3;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    sum_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_sum_res_is_null)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{0, -1, 2, 0}, {4, 0, 0, 0}};
    double mtr2[][10] = {{0, 1, -2, 0}, {-4, 0, 0, 0}};
    double exp[][10] = {{0, 0, 0, 0}, {0, 0, 0, 0}};
    matrix1.n = 2;
    matrix1.m = 4;
    matrix2.n = 2;
    matrix2.m = 4;
    expect.n = 2;
    expect.m = 4;
    result.n = 2;
    result.m = 4;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    sum_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_sum_usual)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{1, 2, 4, 0}, {4, 10, 0, 0}};
    double mtr2[][10] = {{0, 1, -2, 0}, {-4, 0, 3, 0}};
    double exp[][10] = {{1, 3, 2, 0}, {0, 10, 3, 0}};
    matrix1.n = 2;
    matrix1.m = 4;
    matrix2.n = 2;
    matrix2.m = 4;
    expect.n = 2;
    expect.m = 4;
    result.n = 2;
    result.m = 4;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    sum_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

Suite *sum_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("sum");
    
    tc_pos = tcase_create("positives");

    tcase_add_test(tc_pos, test_sum_usual);
    tcase_add_test(tc_pos, test_sum_res_is_null);
    tcase_add_test(tc_pos, test_sum_square_one_is_null);
    tcase_add_test(tc_pos, test_sum_square_both_are_null);
    tcase_add_test(tc_pos, test_sum_square);

    suite_add_tcase(s, tc_pos);
    return s;
}