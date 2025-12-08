#include "unit_tests.h"
#include "struct.h"

START_TEST(test_first_el_res_title)
{
    movie_t array[3];
    array[0].title = "title1";
    array[0].name = "name1";
    array[0].year = 2000;
    array[1].title = "title2";
    array[1].name = "name2";
    array[1].year = 2001;
    array[2].title = "title3";
    array[2].name = "name3";
    array[2].year = 2002;
    int res = bin_search(array, 3, "title", "title1");
    int id = 0;
    ck_assert_int_eq(res, id);
}
END_TEST

START_TEST(test_last_el_res_name)
{
    movie_t array[3];
    array[0].title = "title1";
    array[0].name = "name1";
    array[0].year = 2000;
    array[1].title = "title2";
    array[1].name = "name2";
    array[1].year = 2001;
    array[2].title = "title3";
    array[2].name = "name3";
    array[2].year = 2002;
    int res = bin_search(array, 3, "name", "name3");
    int id = 2;
    ck_assert_int_eq(res, id);
}
END_TEST

START_TEST(test_mid_odd_res_year)
{
    movie_t array[3];
    array[0].title = "title1";
    array[0].name = "name1";
    array[0].year = 2000;
    array[1].title = "title2";
    array[1].name = "name2";
    array[1].year = 2001;
    array[2].title = "title3";
    array[2].name = "name3";
    array[2].year = 2002;
    int res = bin_search(array, 3, "year", "2001");
    int id = 1;
    ck_assert_int_eq(res, id);
}
END_TEST

START_TEST(test_mid_even_res_title)
{
    movie_t array[4];
    array[0].title = "title1";
    array[0].name = "name1";
    array[0].year = 2000;
    array[1].title = "title2";
    array[1].name = "name2";
    array[1].year = 2001;
    array[2].title = "title3";
    array[2].name = "name3";
    array[2].year = 2002;
    array[3].title = "title4";
    array[3].name = "name4";
    array[3].year = 2003;
    int res = bin_search(array, 4, "title", "title3");
    int id = 2;
    ck_assert_int_eq(res, id);
}
END_TEST

START_TEST(test_random_el_name)
{
    movie_t array[6];
    array[0].title = "title1";
    array[0].name = "name1";
    array[0].year = 2000;
    array[1].title = "title2";
    array[1].name = "name2";
    array[1].year = 2001;
    array[2].title = "title3";
    array[2].name = "name3";
    array[2].year = 2002;
    array[3].title = "title4";
    array[3].name = "name4";
    array[3].year = 2003;
    array[4].title = "title5";
    array[4].name = "name5";
    array[4].year = 2004;
    array[5].title = "title6";
    array[5].name = "name6";
    array[5].year = 2005;
    int res = bin_search(array, 6, "name", "name5");
    int id = 4;
    ck_assert_int_eq(res, id);
}
END_TEST

START_TEST(test_no_el_title)
{
    movie_t array[4];
    array[0].title = "title1";
    array[0].name = "name1";
    array[0].year = 2000;
    array[1].title = "title2";
    array[1].name = "name2";
    array[1].year = 2001;
    array[2].title = "title3";
    array[2].name = "name3";
    array[2].year = 2002;
    array[3].title = "title4";
    array[3].name = "name4";
    array[3].year = 2003;
    int res = bin_search(array, 4, "title", "t");
    int id = -1;
    ck_assert_int_eq(res, id);
}
END_TEST

Suite *bin_search_suite(void)
{
    Suite *s;
    TCase *tc;

    s = suite_create("bin_search");
    
    tc = tcase_create("tests");

    tcase_add_test(tc, test_first_el_res_title);
    tcase_add_test(tc, test_last_el_res_name);
    tcase_add_test(tc, test_mid_odd_res_year);
    tcase_add_test(tc, test_mid_even_res_title);
    tcase_add_test(tc, test_random_el_name);
    tcase_add_test(tc, test_no_el_title);

    suite_add_tcase(s, tc);
    return s;
}