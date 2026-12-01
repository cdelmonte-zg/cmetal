// strings3_test.c - Tests for strings3.c

#include "cmetal_exercise.h"

TEST(test_simple_positive) {
    int val;
    ASSERT_EQ(my_strtoi("42", &val), 0);
    ASSERT_EQ(val, 42);
}

TEST(test_negative) {
    int val;
    ASSERT_EQ(my_strtoi("-7", &val), 0);
    ASSERT_EQ(val, -7);
}

TEST(test_leading_whitespace_and_plus) {
    int val;
    ASSERT_EQ(my_strtoi("  +123", &val), 0);
    ASSERT_EQ(val, 123);
}

TEST(test_zero) {
    int val;
    ASSERT_EQ(my_strtoi("0", &val), 0);
    ASSERT_EQ(val, 0);
}

TEST(test_invalid_no_digits) {
    int val;
    ASSERT_EQ(my_strtoi("abc", &val), -1);
}

TEST(test_invalid_empty) {
    int val;
    ASSERT_EQ(my_strtoi("", &val), -1);
}

TEST(test_invalid_null) {
    int val;
    ASSERT_EQ(my_strtoi(NULL, &val), -1);
}

TEST(test_invalid_sign_only) {
    int val;
    ASSERT_EQ(my_strtoi("-", &val), -1);
}

TEST(test_stops_at_non_digit) {
    int val;
    ASSERT_EQ(my_strtoi("99bottles", &val), 0);
    ASSERT_EQ(val, 99);
}

TEST(test_int_max) {
    int val;
    ASSERT_EQ(my_strtoi("2147483647", &val), 0);
    ASSERT_EQ(val, INT_MAX);
}

TEST(test_int_min) {
    int val;
    ASSERT_EQ(my_strtoi("-2147483648", &val), 0);
    ASSERT_EQ(val, INT_MIN);
}

TEST(test_overflow_positive) {
    int val;
    ASSERT_EQ(my_strtoi("2147483648", &val), -2);
}

TEST(test_overflow_negative) {
    int val;
    ASSERT_EQ(my_strtoi("-2147483649", &val), -2);
}

TEST(test_overflow_large) {
    int val;
    ASSERT_EQ(my_strtoi("99999999999", &val), -2);
}

TEST(test_overflow_very_long_number) {
    /* These numbers do not fit in 64 bits either. */
    int val;
    ASSERT_EQ(my_strtoi("9999999999999999999999999", &val), -2);
    ASSERT_EQ(my_strtoi("-9999999999999999999999999", &val),
              -2);
}

int main(void) {
    RUN_TEST(test_simple_positive);
    RUN_TEST(test_negative);
    RUN_TEST(test_leading_whitespace_and_plus);
    RUN_TEST(test_zero);
    RUN_TEST(test_invalid_no_digits);
    RUN_TEST(test_invalid_empty);
    RUN_TEST(test_invalid_null);
    RUN_TEST(test_invalid_sign_only);
    RUN_TEST(test_stops_at_non_digit);
    RUN_TEST(test_int_max);
    RUN_TEST(test_int_min);
    RUN_TEST(test_overflow_positive);
    RUN_TEST(test_overflow_negative);
    RUN_TEST(test_overflow_large);
    RUN_TEST(test_overflow_very_long_number);
    TEST_REPORT();
}
