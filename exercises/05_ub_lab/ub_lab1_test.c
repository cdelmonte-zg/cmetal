// ub_lab1_test.c - Tests for ub_lab1.c

#include "cmetal_exercise.h"

TEST(test_set_low_bit) {
    unsigned int flags = 0;
    set_bit(&flags, 0);
    ASSERT(check_bit(flags, 0));
}

TEST(test_set_middle_bit) {
    unsigned int flags = 0;
    set_bit(&flags, 15);
    ASSERT(check_bit(flags, 15));
    ASSERT(!check_bit(flags, 14));
}

TEST(test_set_high_bit) {
    unsigned int flags = 0;
    set_bit(&flags, 31);
    ASSERT(check_bit(flags, 31));
}

TEST(test_clear_bit) {
    unsigned int flags = 0;
    set_bit(&flags, 10);
    ASSERT(check_bit(flags, 10));
    clear_bit(&flags, 10);
    ASSERT(!check_bit(flags, 10));
}

TEST(test_clear_high_bit) {
    unsigned int flags = 0;
    set_bit(&flags, 31);
    clear_bit(&flags, 31);
    ASSERT(!check_bit(flags, 31));
    ASSERT_EQ(flags, 0u);
}

TEST(test_multiple_bits) {
    unsigned int flags = 0;
    set_bit(&flags, 0);
    set_bit(&flags, 15);
    set_bit(&flags, 31);
    ASSERT(check_bit(flags, 0));
    ASSERT(check_bit(flags, 15));
    ASSERT(check_bit(flags, 31));
    ASSERT(!check_bit(flags, 7));
}

TEST(test_clear_preserves_others) {
    unsigned int flags = 0;
    set_bit(&flags, 5);
    set_bit(&flags, 10);
    clear_bit(&flags, 5);
    ASSERT(!check_bit(flags, 5));
    ASSERT(check_bit(flags, 10));
}

int main(void) {
    RUN_TEST(test_set_low_bit);
    RUN_TEST(test_set_middle_bit);
    RUN_TEST(test_set_high_bit);
    RUN_TEST(test_clear_bit);
    RUN_TEST(test_clear_high_bit);
    RUN_TEST(test_multiple_bits);
    RUN_TEST(test_clear_preserves_others);
    TEST_REPORT();
}
