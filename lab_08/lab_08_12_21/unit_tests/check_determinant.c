#include "unit_tests.h"
#include "matrix.h"


START_TEST(test_det_2_2)
{
    int rc;
    double det = 0;
    matrix_t matrix;
    double res = -2;
    double mtr[][10] = {{1, 2}, {3, 4}};
    matrix.n = 2;
    matrix.m = 2;
    matrix.data = allocate_matrix(matrix.n, matrix.m);
    mtrcpy(mtr, &matrix);
    rc = determinant(&matrix, &det);
    free_matrix(&matrix);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_double_eq(det, res);
}
END_TEST

START_TEST(test_det_1_1)
{
    int rc;
    double det = 0;
    matrix_t matrix;
    double res = 1;
    double mtr[][10] = {{1}};
    matrix.n = 1;
    matrix.m = 1;
    matrix.data = allocate_matrix(matrix.n, matrix.m);
    mtrcpy(mtr, &matrix);
    rc = determinant(&matrix, &det);
    free_matrix(&matrix);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_double_eq(det, res);
}
END_TEST

START_TEST(test_det_null)
{
    int rc;
    double det = 0;
    matrix_t matrix;
    double res = 0;
    double mtr[][10] = {{1, 2}, {3, 6}};
    matrix.n = 2;
    matrix.m = 2;
    matrix.data = allocate_matrix(matrix.n, matrix.m);
    mtrcpy(mtr, &matrix);
    rc = determinant(&matrix, &det);
    free_matrix(&matrix);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_double_eq(det, res);
}
END_TEST

START_TEST(test_det_usual)
{
    int rc;
    double det = 0;
    matrix_t matrix;
    double res = -258;
    double mtr[][10] = {{1, -2, 3}, {4, 5, 6}, {7, 8, -9}};
    matrix.n = 3;
    matrix.m = 3;
    matrix.data = allocate_matrix(matrix.n, matrix.m);
    mtrcpy(mtr, &matrix);
    rc = determinant(&matrix, &det);
    free_matrix(&matrix);
    ck_assert_int_eq(rc, EXIT_SUCCESS);
    ck_assert_double_eq(det, res);
}
END_TEST

Suite *det_suite(void)
{
    Suite *s;
    TCase *tc_pos;

    s = suite_create("det");
    
    tc_pos = tcase_create("positives");

    tcase_add_test(tc_pos, test_det_2_2);
    tcase_add_test(tc_pos, test_det_1_1);
    tcase_add_test(tc_pos, test_det_null);
    tcase_add_test(tc_pos, test_det_usual);

    suite_add_tcase(s, tc_pos);

    return s;
}
