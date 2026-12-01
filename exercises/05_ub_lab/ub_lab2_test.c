// ub_lab2_test.c - Tests for ub_lab2.c

#include "cmetal_exercise.h"

TEST(test_zero_bits) {
    uint32_t bits = float_to_bits(0.0f);
    ASSERT_EQ(bits, 0u);
}

TEST(test_one_bits) {
    /* IEEE 754: 1.0f = 0x3F800000 */
    uint32_t bits = float_to_bits(1.0f);
    ASSERT_EQ(bits, 0x3F800000u);
}

TEST(test_roundtrip) {
    float original = 42.5f;
    uint32_t bits = float_to_bits(original);
    float result = bits_to_float(bits);
    ASSERT(original == result);
}

TEST(test_negative_roundtrip) {
    float original = -123.456f;
    uint32_t bits = float_to_bits(original);
    float result = bits_to_float(bits);
    ASSERT(original == result);
}

TEST(test_sign_positive) {
    ASSERT(!float_is_negative(1.0f));
    ASSERT(!float_is_negative(0.0f));
}

TEST(test_sign_negative) {
    ASSERT(float_is_negative(-1.0f));
    ASSERT(float_is_negative(-0.001f));
}

int main(void) {
    RUN_TEST(test_zero_bits);
    RUN_TEST(test_one_bits);
    RUN_TEST(test_roundtrip);
    RUN_TEST(test_negative_roundtrip);
    RUN_TEST(test_sign_positive);
    RUN_TEST(test_sign_negative);
    TEST_REPORT();
}
