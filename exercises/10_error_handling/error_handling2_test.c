// error_handling2_test.c - Tests for error_handling2.c

#include "cmetal_exercise.h"

TEST(test_valid_pair) {
    int a = 0, b = 0;
    int err = read_pair("42,17", &a, &b);
    ASSERT_EQ(err, 0);
    ASSERT_EQ(a, 42);
    ASSERT_EQ(b, 17);
}

TEST(test_negative_numbers) {
    int a = 0, b = 0;
    int err = read_pair("-5,10", &a, &b);
    ASSERT_EQ(err, 0);
    ASSERT_EQ(a, -5);
    ASSERT_EQ(b, 10);
}

TEST(test_both_negative) {
    int a = 0, b = 0;
    int err = read_pair("-3,-7", &a, &b);
    ASSERT_EQ(err, 0);
    ASSERT_EQ(a, -3);
    ASSERT_EQ(b, -7);
}

TEST(test_zeros) {
    int a = 99, b = 99;
    int err = read_pair("0,0", &a, &b);
    ASSERT_EQ(err, 0);
    ASSERT_EQ(a, 0);
    ASSERT_EQ(b, 0);
}

TEST(test_null_input) {
    int a = 99, b = 99;
    int err = read_pair(NULL, &a, &b);
    ASSERT_EQ(err, -1);
    /* The function did not change a or b. */
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_empty_input) {
    int a = 99, b = 99;
    int err = read_pair("", &a, &b);
    ASSERT_EQ(err, -1);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_missing_comma) {
    int a = 99, b = 99;
    int err = read_pair("12345", &a, &b);
    ASSERT_EQ(err, -2);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_invalid_first_number) {
    int a = 99, b = 99;
    int err = read_pair("abc,5", &a, &b);
    ASSERT_EQ(err, -3);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_invalid_second_number) {
    int a = 99, b = 99;
    int err = read_pair("5,xyz", &a, &b);
    ASSERT_EQ(err, -4);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_number_too_big_for_int) {
    int a = 99, b = 99;
    /* The first number has only digits, but its value does
     * not fit in an int. */
    int err = read_pair("9999999999,1", &a, &b);
    ASSERT_EQ(err, -3);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_extremely_large_first_number) {
    int a = 99, b = 99;
    /* The first number is too large for an integer type of
     * any width. The check must come before the arithmetic. */
    int err = read_pair(
        "999999999999999999999999"
        "999999999999999999999999,1", &a, &b);
    ASSERT_EQ(err, -3);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_int_boundaries) {
    int a = 0, b = 0;
    ASSERT_EQ(read_pair("2147483647,-2147483648", &a, &b), 0);
    ASSERT_EQ(a, INT_MAX);
    ASSERT_EQ(b, INT_MIN);
}

TEST(test_empty_before_comma) {
    int a = 99, b = 99;
    int err = read_pair(",5", &a, &b);
    ASSERT_EQ(err, -3);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_empty_after_comma) {
    int a = 99, b = 99;
    int err = read_pair("5,", &a, &b);
    ASSERT_EQ(err, -4);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

TEST(test_second_number_too_big) {
    int a = 99, b = 99;
    /* The first number is valid. The second one does not fit
     * in an int. The function must not change a or b. */
    int err = read_pair("5,9999999999", &a, &b);
    ASSERT_EQ(err, -4);
    ASSERT_EQ(a, 99);
    ASSERT_EQ(b, 99);
}

int main(void) {
    RUN_TEST(test_valid_pair);
    RUN_TEST(test_negative_numbers);
    RUN_TEST(test_both_negative);
    RUN_TEST(test_zeros);
    RUN_TEST(test_null_input);
    RUN_TEST(test_empty_input);
    RUN_TEST(test_missing_comma);
    RUN_TEST(test_invalid_first_number);
    RUN_TEST(test_invalid_second_number);
    RUN_TEST(test_number_too_big_for_int);
    RUN_TEST(test_extremely_large_first_number);
    RUN_TEST(test_second_number_too_big);
    RUN_TEST(test_int_boundaries);
    RUN_TEST(test_empty_before_comma);
    RUN_TEST(test_empty_after_comma);
    TEST_REPORT();
}
