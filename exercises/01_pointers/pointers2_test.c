// pointers2_test.c - Tests for pointers2.c

#include "cmetal_exercise.h"

TEST(test_swap_direct) {
    /* swap is part of the exercise. It must work even if
     * reverse_array does not call it. */
    int a = 1, b = 2;
    swap(&a, &b);
    ASSERT_EQ(a, 2);
    ASSERT_EQ(b, 1);
}

TEST(test_reverse_five) {
    int a[] = {1, 2, 3, 4, 5};
    reverse_array(a, 5);
    ASSERT_EQ(a[0], 5); ASSERT_EQ(a[1], 4); ASSERT_EQ(a[2], 3);
    ASSERT_EQ(a[3], 2); ASSERT_EQ(a[4], 1);
}

TEST(test_reverse_two) {
    int b[] = {10, 20};
    reverse_array(b, 2);
    ASSERT_EQ(b[0], 20); ASSERT_EQ(b[1], 10);
}

TEST(test_reverse_one) {
    int c[] = {42};
    reverse_array(c, 1);
    ASSERT_EQ(c[0], 42);
}

TEST(test_reverse_zero) {
    int d[] = {7};
    reverse_array(d, 0);
    ASSERT_EQ(d[0], 7);
}

int main(void) {
    RUN_TEST(test_swap_direct);
    RUN_TEST(test_reverse_five);
    RUN_TEST(test_reverse_two);
    RUN_TEST(test_reverse_one);
    RUN_TEST(test_reverse_zero);
    TEST_REPORT();
}
