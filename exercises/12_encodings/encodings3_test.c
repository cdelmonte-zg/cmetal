// encodings3_test.c - Tests for encodings3.c

#include "cmetal_exercise.h"

TEST(test_width1_is_a_bitmap) {
    const uint32_t bits[8] = {1, 0, 1, 1, 0, 1, 0, 0};
    uint8_t buf[8] = {0xAA, 0xAA, 0xAA, 0xAA,
                      0xAA, 0xAA, 0xAA, 0xAA};
    ASSERT_EQ(pack_bits(bits, 8, 1, buf), 1u);
    /* 0x2D is 00101101 in binary. The first value is bit 0. */
    ASSERT_EQ(buf[0], 0x2D);
}

TEST(test_width5_known_bytes) {
    const uint32_t vals[8] = {3, 7, 31, 0, 15, 1, 22, 9};
    uint8_t buf[8];
    ASSERT_EQ(pack_bits(vals, 8, 5, buf), 5u);
    uint32_t back[8] = {0};
    ASSERT_EQ(unpack_bits(buf, 8, 5, back), 5u);
    for (int i = 0; i < 8; i++) {
        ASSERT_EQ(back[i], vals[i]);
    }
}

TEST(test_nine_bits_take_two_bytes) {
    /* 3 values of 3 bits take 9 bits, which is 2 bytes. The
     * second byte holds one bit. pack_bits must write it. */
    const uint32_t vals[3] = {5, 2, 7};
    uint8_t buf[4] = {0xEE, 0xEE, 0xEE, 0xEE};
    ASSERT_EQ(pack_bits(vals, 3, 3, buf), 2u);
    /* 5 is 101, 2 is 010 and 7 is 111. The first byte is
     * 11010101 and the second byte is 00000001. */
    ASSERT_EQ(buf[0], 0xD5);
    ASSERT_EQ(buf[1], 0x01);
    uint32_t back[3] = {0};
    ASSERT_EQ(unpack_bits(buf, 3, 3, back), 2u);
    ASSERT_EQ(back[0], 5u);
    ASSERT_EQ(back[1], 2u);
    ASSERT_EQ(back[2], 7u);
}

TEST(test_width32_full_values) {
    const uint32_t vals[3] = {0, 0xDEADBEEFu, UINT32_MAX};
    uint8_t buf[12];
    ASSERT_EQ(pack_bits(vals, 3, 32, buf), 12u);
    uint32_t back[3] = {1, 1, 1};
    ASSERT_EQ(unpack_bits(buf, 3, 32, back), 12u);
    ASSERT_EQ(back[0], 0u);
    ASSERT_EQ(back[1], 0xDEADBEEFu);
    ASSERT_EQ(back[2], UINT32_MAX);
}

TEST(test_roundtrip_every_width) {
    uint8_t buf[32];
    for (unsigned width = 1; width <= 32; width++) {
        /* max is the largest value that fits in width bits. */
        uint32_t max = UINT32_MAX;
        if (width < 32) {
            max = (1u << width) - 1u;
        }
        const uint32_t vals[3] = {max, 0, max / 2};
        uint32_t back[3] = {7, 7, 7};
        size_t expected = (3 * width + 7) / 8;
        ASSERT_EQ(pack_bits(vals, 3, width, buf), expected);
        ASSERT_EQ(unpack_bits(buf, 3, width, back), expected);
        ASSERT_EQ(back[0], max);
        ASSERT_EQ(back[1], 0u);
        ASSERT_EQ(back[2], max / 2);
    }
}

int main(void) {
    RUN_TEST(test_width1_is_a_bitmap);
    RUN_TEST(test_width5_known_bytes);
    RUN_TEST(test_nine_bits_take_two_bytes);
    RUN_TEST(test_width32_full_values);
    RUN_TEST(test_roundtrip_every_width);
    TEST_REPORT();
}
