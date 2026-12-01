// pointers1_test.c - Tests for pointers1.c

#include "cmetal_exercise.h"

TEST(test_five_elements) {
    int a[] = {10, 20, 30, 40, 50};
    ASSERT_EQ(array_sum(a, sizeof(a) / sizeof(a[0])), 150);
}

TEST(test_single_element) {
    int b[] = {1};
    ASSERT_EQ(array_sum(b, sizeof(b) / sizeof(b[0])), 1);
}

TEST(test_negative_numbers) {
    int c[] = {-5, 5, -10, 10};
    ASSERT_EQ(array_sum(c, sizeof(c) / sizeof(c[0])), 0);
}

int main(void) {
    RUN_TEST(test_five_elements);
    RUN_TEST(test_single_element);
    RUN_TEST(test_negative_numbers);
    TEST_REPORT();
}
