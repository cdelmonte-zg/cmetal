// ub_lab4_test.c - Tests for ub_lab4.c

#include "cmetal_exercise.h"

TEST(test_zero) {
    int result;
    ASSERT_EQ(factorial(0, &result), 0);
    ASSERT_EQ(result, 1);
}

TEST(test_one) {
    int result;
    ASSERT_EQ(factorial(1, &result), 0);
    ASSERT_EQ(result, 1);
}

TEST(test_small_values) {
    int result;
    ASSERT_EQ(factorial(5, &result), 0);
    ASSERT_EQ(result, 120);

    ASSERT_EQ(factorial(6, &result), 0);
    ASSERT_EQ(result, 720);
}

TEST(test_twelve) {
    /* 12! = 479001600 fits in a 32-bit int. */
    int result;
    ASSERT_EQ(factorial(12, &result), 0);
    ASSERT_EQ(result, 479001600);
}

TEST(test_overflow_detected) {
    /* 13! = 6227020800 does not fit in a 32-bit int. */
    int result;
    ASSERT_EQ(factorial(13, &result), -1);
    ASSERT_EQ(factorial(20, &result), -1);
}

TEST(test_large_input) {
    /* 25! does not fit in 64 bits either. */
    int result;
    ASSERT_EQ(factorial(25, &result), -1);
    ASSERT_EQ(factorial(100, &result), -1);
}

TEST(test_negative_input) {
    int result;
    ASSERT_EQ(factorial(-1, &result), -1);
}

int main(void) {
    RUN_TEST(test_zero);
    RUN_TEST(test_one);
    RUN_TEST(test_small_values);
    RUN_TEST(test_twelve);
    RUN_TEST(test_overflow_detected);
    RUN_TEST(test_large_input);
    RUN_TEST(test_negative_input);
    TEST_REPORT();
}
