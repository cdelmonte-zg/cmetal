// error_handling1_test.c - Tests for error_handling1.c

#include "cmetal_exercise.h"

TEST(test_divide_basic) {
    int result;
    int err = safe_divide(10, 3, &result);
    ASSERT_EQ(err, MATH_OK);
    ASSERT_EQ(result, 3);
}

TEST(test_divide_exact) {
    int result;
    int err = safe_divide(21, 7, &result);
    ASSERT_EQ(err, MATH_OK);
    ASSERT_EQ(result, 3);
}

TEST(test_divide_negative) {
    int result;
    int err = safe_divide(-15, 5, &result);
    ASSERT_EQ(err, MATH_OK);
    ASSERT_EQ(result, -3);
}

TEST(test_divide_by_zero) {
    int result = 999;
    int err = safe_divide(10, 0, &result);
    ASSERT_EQ(err, MATH_DIV_ZERO);
    /* The function did not change result. */
    ASSERT_EQ(result, 999);
}

TEST(test_divide_overflow) {
    int result = 999;
    int err = safe_divide(INT_MIN, -1, &result);
    ASSERT_EQ(err, MATH_OVERFLOW);
    /* The function did not change result. */
    ASSERT_EQ(result, 999);
}

TEST(test_divide_zero_numerator) {
    int result;
    int err = safe_divide(0, 5, &result);
    ASSERT_EQ(err, MATH_OK);
    ASSERT_EQ(result, 0);
}

TEST(test_modulo_basic) {
    int result;
    int err = safe_modulo(10, 3, &result);
    ASSERT_EQ(err, MATH_OK);
    ASSERT_EQ(result, 1);
}

TEST(test_modulo_by_zero) {
    int result = 999;
    int err = safe_modulo(10, 0, &result);
    ASSERT_EQ(err, MATH_DIV_ZERO);
    ASSERT_EQ(result, 999);
}

TEST(test_modulo_overflow) {
    int result = 999;
    int err = safe_modulo(INT_MIN, -1, &result);
    ASSERT_EQ(err, MATH_OVERFLOW);
    ASSERT_EQ(result, 999);
}

TEST(test_modulo_no_remainder) {
    int result;
    int err = safe_modulo(12, 4, &result);
    ASSERT_EQ(err, MATH_OK);
    ASSERT_EQ(result, 0);
}

int main(void) {
    RUN_TEST(test_divide_basic);
    RUN_TEST(test_divide_exact);
    RUN_TEST(test_divide_negative);
    RUN_TEST(test_divide_by_zero);
    RUN_TEST(test_divide_overflow);
    RUN_TEST(test_divide_zero_numerator);
    RUN_TEST(test_modulo_basic);
    RUN_TEST(test_modulo_by_zero);
    RUN_TEST(test_modulo_overflow);
    RUN_TEST(test_modulo_no_remainder);
    TEST_REPORT();
}
