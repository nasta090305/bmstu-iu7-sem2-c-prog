#include "unit_tests.h"
#include "matrix.h"

int main(void)
{
    int no_failed = 0;
    Suite *s1 = sum_suite();
    Suite *s2 = mul_suite();
    Suite *s3 = det_suite();
    SRunner *runner1 = srunner_create(s1);
    SRunner *runner2 = srunner_create(s2);
    SRunner *runner3 = srunner_create(s3);

    srunner_run_all(runner1, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner1);
    srunner_free(runner1);

    srunner_run_all(runner2, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner2);
    srunner_free(runner2);

    srunner_run_all(runner3, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner3);
    srunner_free(runner3);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}