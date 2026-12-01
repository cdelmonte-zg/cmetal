// ub1_test.c - Tests for ub1.c

#include "cmetal_exercise.h"

TEST(test_normal_add) {
    int result;
    ASSERT_EQ(safe_add(1, 2, &result), 0);
    ASSERT_EQ(result, 3);
}

TEST(test_negative_add) {
    int result;
    ASSERT_EQ(safe_add(-5, -3, &result), 0);
    ASSERT_EQ(result, -8);
}

TEST(test_zero) {
    int result;
    ASSERT_EQ(safe_add(0, 0, &result), 0);
    ASSERT_EQ(result, 0);
}

TEST(test_overflow_detected) {
    int result;
    ASSERT_NE(safe_add(INT_MAX, 1, &result), 0);
    ASSERT_NE(safe_add(INT_MAX, INT_MAX, &result), 0);
}

TEST(test_negative_overflow_detected) {
    int result;
    ASSERT_NE(safe_add(INT_MIN, -1, &result), 0);
    ASSERT_NE(safe_add(INT_MIN, INT_MIN, &result), 0);
}

TEST(test_edge_cases_no_overflow) {
    int result;
    ASSERT_EQ(safe_add(INT_MAX, 0, &result), 0);
    ASSERT_EQ(result, INT_MAX);
    ASSERT_EQ(safe_add(INT_MIN, 0, &result), 0);
    ASSERT_EQ(result, INT_MIN);
    ASSERT_EQ(safe_add(INT_MAX, -1, &result), 0);
    ASSERT_EQ(result, INT_MAX - 1);
}

int main(void) {
    RUN_TEST(test_normal_add);
    RUN_TEST(test_negative_add);
    RUN_TEST(test_zero);
    RUN_TEST(test_overflow_detected);
    RUN_TEST(test_negative_overflow_detected);
    RUN_TEST(test_edge_cases_no_overflow);
    TEST_REPORT();
}
