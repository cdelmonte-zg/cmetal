// function_pointers1_test.c - Tests for function_pointers1.c

#include "cmetal_exercise.h"

TEST(test_map_square) {
    int a[] = {1, 2, 3, 4, 5};
    array_map(a, 5, square);
    ASSERT_EQ(a[0], 1);
    ASSERT_EQ(a[1], 4);
    ASSERT_EQ(a[2], 9);
    ASSERT_EQ(a[3], 16);
    ASSERT_EQ(a[4], 25);
}

TEST(test_map_negate) {
    int a[] = {10, -20, 30};
    array_map(a, 3, negate);
    ASSERT_EQ(a[0], -10);
    ASSERT_EQ(a[1], 20);
    ASSERT_EQ(a[2], -30);
}

TEST(test_map_double) {
    int a[] = {0, 3, -7};
    array_map(a, 3, double_val);
    ASSERT_EQ(a[0], 0);
    ASSERT_EQ(a[1], 6);
    ASSERT_EQ(a[2], -14);
}

TEST(test_map_chain) {
    int a[] = {2, 3};
    array_map(a, 2, square);
    array_map(a, 2, negate);
    ASSERT_EQ(a[0], -4);
    ASSERT_EQ(a[1], -9);
}

int main(void) {
    RUN_TEST(test_map_square);
    RUN_TEST(test_map_negate);
    RUN_TEST(test_map_double);
    RUN_TEST(test_map_chain);
    TEST_REPORT();
}
