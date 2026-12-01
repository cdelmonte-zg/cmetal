// ub2_test.c - Tests for ub2.c

#include "cmetal_exercise.h"

TEST(test_fill_from_zero) {
    int arr[4] = {-1, -1, -1, -1};
    fill_sequence(arr, 4, 0);
    ASSERT_EQ(arr[0], 0);
    ASSERT_EQ(arr[1], 1);
    ASSERT_EQ(arr[2], 2);
    ASSERT_EQ(arr[3], 3);
}

TEST(test_fill_with_offset) {
    int arr[3] = {-1, -1, -1};
    fill_sequence(arr, 3, 100);
    ASSERT_EQ(arr[0], 100);
    ASSERT_EQ(arr[1], 101);
    ASSERT_EQ(arr[2], 102);
}

TEST(test_fill_empty) {
    int arr[1] = {42};
    fill_sequence(arr, 0, 7);
    ASSERT_EQ(arr[0], 42);  /* untouched */
}

TEST(test_copy_basic) {
    int src[4] = {5, 6, 7, 8};
    int dst[4] = {0, 0, 0, 0};
    copy_ints(src, dst, 4);
    ASSERT_EQ(dst[0], 5);
    ASSERT_EQ(dst[1], 6);
    ASSERT_EQ(dst[2], 7);
    ASSERT_EQ(dst[3], 8);
}

TEST(test_copy_single) {
    int src[1] = {-9};
    int dst[1] = {0};
    copy_ints(src, dst, 1);
    ASSERT_EQ(dst[0], -9);
}

int main(void) {
    RUN_TEST(test_fill_from_zero);
    RUN_TEST(test_fill_with_offset);
    RUN_TEST(test_fill_empty);
    RUN_TEST(test_copy_basic);
    RUN_TEST(test_copy_single);
    TEST_REPORT();
}
