// bitwise1_test.c - Tests for bitwise1.c

#include "cmetal_exercise.h"

TEST(test_count_zero) {
    ASSERT_EQ(count_set_bits(0), 0);
}

TEST(test_count_0xff) {
    ASSERT_EQ(count_set_bits(0xFF), 8);
}

TEST(test_count_all_ones) {
    /* unsigned int has 32 bits. The assert in bitwise1.c
     * checks it. */
    ASSERT_EQ(count_set_bits(UINT_MAX), 32);
}

TEST(test_power_of_two_one) {
    ASSERT_EQ(is_power_of_two(1), 1);
}

TEST(test_power_of_two_64) {
    ASSERT_EQ(is_power_of_two(64), 1);
}

TEST(test_power_of_two_zero) {
    ASSERT_EQ(is_power_of_two(0), 0);
}

TEST(test_power_of_two_six) {
    ASSERT_EQ(is_power_of_two(6), 0);
}

int main(void) {
    RUN_TEST(test_count_zero);
    RUN_TEST(test_count_0xff);
    RUN_TEST(test_count_all_ones);
    RUN_TEST(test_power_of_two_one);
    RUN_TEST(test_power_of_two_64);
    RUN_TEST(test_power_of_two_zero);
    RUN_TEST(test_power_of_two_six);
    TEST_REPORT();
}
