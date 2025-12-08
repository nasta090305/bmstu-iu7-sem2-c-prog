#include "unit_tests.h"
#include "matrix.h"

START_TEST(test_mul_square)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    double mtr2[][10] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    double exp[][10] = {{30, 36, 42}, {66, 81, 96}, {102, 126, 150}};
    matrix1.n = 3;
    matrix1.m = 3;
    matrix2.n = 3;
    matrix2.m = 3;
    expect.n = 3;
    expect.m = 3;
    result.n = matrix1.n;
    result.m = matrix2.m;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    mul_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_mul_usual)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{1, 2}, {0, 0}, {0, 3}};
    double mtr2[][10] = {{3, 0, 0, 1}, {0, 2, 0, 0}};
    double exp[][10] = {{3, 4, 0, 1}, {0, 0, 0, 0}, {0, 6, 0, 0}};
    matrix1.n = 3;
    matrix1.m = 2;
    matrix2.n = 2;
    matrix2.m = 4;
    expect.n = 3;
    expect.m = 4;
    result.n = matrix1.n;
    result.m = matrix2.m;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    mul_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_mul_res_null)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{1, 0}, {1, 0}, {0, 0}};
    double mtr2[][10] = {{0, 0, 0, 0}, {0, 1, 1, 0}};
    double exp[][10] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
    matrix1.n = 3;
    matrix1.m = 2;
    matrix2.n = 2;
    matrix2.m = 4;
    expect.n = 3;
    expect.m = 4;
    result.n = matrix1.n;
    result.m = matrix2.m;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    mul_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_mul_one_null)
{
    matrix_t matrix1, matrix2, result, expect;
    int rc;
    double mtr1[][10] = {{0, 0}, {0, 0}, {0, 0}};
    double mtr2[][10] = {{1, 2, 3, 4}, {8, 1, 1, 7}};
    double exp[][10] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
    matrix1.n = 3;
    matrix1.m = 2;
    matrix2.n = 2;
    matrix2.m = 4;
    expect.n = 3;
    expect.m = 4;
    result.n = matrix1.n;
    result.m = matrix2.m;
    matrix1.data = allocate_matrix(matrix1.n, matrix1.m);
    matrix2.data = allocate_matrix(matrix2.n, matrix2.m);
    expect.data = allocate_matrix(expect.n, expect.m);
    result.data = allocate_matrix(result.n, result.m);
    mtrcpy(mtr1, &matrix1);
    mtrcpy(mtr2, &matrix2);
    mtrcpy(exp, &expect);
    mul_matrix(&matrix1, &matrix2, &result);
    rc = mtrcmp(&result, &expect);
    free_matrix(&matrix1);
    free_matrix(&matrix2);
    free_matrix(&result);
    free_matrix(&expect);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
}
END_TEST

Suite *mul_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("mul");
    
    tc_pos = tcase_create("positives");

    tcase_add_test(tc_pos, test_mul_usual);
    tcase_add_test(tc_pos, test_mul_one_null);
    tcase_add_test(tc_pos, test_mul_res_null);
    tcase_add_test(tc_pos, test_mul_square);

    suite_add_tcase(s, tc_pos);
    return s;
}