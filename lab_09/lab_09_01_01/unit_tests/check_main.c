#include "unit_tests.h"
#include "struct.h"

int main(void)
{
    int no_failed = 0;
    Suite *s = bin_search_suite();

    SRunner *runner = srunner_create(s);

    srunner_run_all(runner, CK_VERBOSE);
    no_failed += srunner_ntests_failed(runner);
    srunner_free(runner);

    return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}