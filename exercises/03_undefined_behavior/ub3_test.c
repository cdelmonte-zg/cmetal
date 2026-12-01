// ub3_test.c - Tests for ub3.c

#include "cmetal_exercise.h"

TEST(test_square_small) {
    ASSERT_EQ(square_u16(0), 0u);
    ASSERT_EQ(square_u16(1), 1u);
    ASSERT_EQ(square_u16(300), 90000u);
}

TEST(test_square_medium_values) {
    /* 46340^2 fits in int; 46341^2 does not. */
    ASSERT_EQ(square_u16(46340), 2147395600u);
    ASSERT_EQ(square_u16(46341), 2147488281u);
}

TEST(test_square_max) {
    ASSERT_EQ(square_u16(65535), 4294836225u);
}

TEST(test_dot_small) {
    uint16_t a[3] = {1, 2, 3};
    uint16_t b[3] = {4, 5, 6};
    ASSERT_EQ(dot_u16(a, b, 3), 32u);
}

TEST(test_dot_large_products) {
    uint16_t a[2] = {65535, 65535};
    uint16_t b[2] = {65535, 65535};
    /* 2 * 4294836225 wraps modulo 2^32. This is defined for
     * unsigned types. */
    ASSERT_EQ(dot_u16(a, b, 2), 4294705154u);
}

TEST(test_dot_empty) {
    ASSERT_EQ(dot_u16(NULL, NULL, 0), 0u);
}

int main(void) {
    RUN_TEST(test_square_small);
    RUN_TEST(test_square_medium_values);
    RUN_TEST(test_square_max);
    RUN_TEST(test_dot_small);
    RUN_TEST(test_dot_large_products);
    RUN_TEST(test_dot_empty);
    TEST_REPORT();
}
