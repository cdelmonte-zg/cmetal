// bitwise3_test.c - Tests for bitwise3.c

#include "cmetal_exercise.h"

TEST(test_next_pow2_five) {
    ASSERT_EQ(next_power_of_two(5), 8u);
}

TEST(test_next_pow2_eight) {
    ASSERT_EQ(next_power_of_two(8), 8u);
}

TEST(test_next_pow2_one) {
    ASSERT_EQ(next_power_of_two(1), 1u);
}

TEST(test_next_pow2_zero) {
    ASSERT_EQ(next_power_of_two(0), 1u);
}

TEST(test_highest_bit_one) {
    ASSERT_EQ(highest_set_bit(1), 0);
}

TEST(test_highest_bit_128) {
    ASSERT_EQ(highest_set_bit(128), 7);
}

TEST(test_highest_bit_zero) {
    ASSERT_EQ(highest_set_bit(0), -1);
}

TEST(test_highest_bit_255) {
    ASSERT_EQ(highest_set_bit(255), 7);
}

TEST(test_swap_nibbles_ab) {
    ASSERT_EQ(swap_nibbles(0xAB), 0xBAu);
}

TEST(test_swap_nibbles_12) {
    ASSERT_EQ(swap_nibbles(0x12), 0x21u);
}

TEST(test_swap_nibbles_f0) {
    ASSERT_EQ(swap_nibbles(0xF0), 0x0Fu);
}

int main(void) {
    RUN_TEST(test_next_pow2_five);
    RUN_TEST(test_next_pow2_eight);
    RUN_TEST(test_next_pow2_one);
    RUN_TEST(test_next_pow2_zero);
    RUN_TEST(test_highest_bit_one);
    RUN_TEST(test_highest_bit_128);
    RUN_TEST(test_highest_bit_zero);
    RUN_TEST(test_highest_bit_255);
    RUN_TEST(test_swap_nibbles_ab);
    RUN_TEST(test_swap_nibbles_12);
    RUN_TEST(test_swap_nibbles_f0);
    TEST_REPORT();
}
