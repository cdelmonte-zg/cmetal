// bitwise2_test.c - Tests for bitwise2.c

#include "cmetal_exercise.h"

TEST(test_pack_rgb) {
    ASSERT_EQ(pack_rgb(0xFF, 0x00, 0x80), (uint32_t)0x00FF0080);
}

TEST(test_pack_rgb_white) {
    ASSERT_EQ(pack_rgb(0xFF, 0xFF, 0xFF), (uint32_t)0x00FFFFFF);
}

TEST(test_pack_rgb_black) {
    ASSERT_EQ(pack_rgb(0x00, 0x00, 0x00), (uint32_t)0x00000000);
}

TEST(test_unpack_roundtrip) {
    uint32_t color = pack_rgb(0xAA, 0xBB, 0xCC);
    uint8_t r, g, b;
    unpack_rgb(color, &r, &g, &b);
    ASSERT_EQ(r, 0xAA);
    ASSERT_EQ(g, 0xBB);
    ASSERT_EQ(b, 0xCC);
}

TEST(test_unpack_known) {
    uint8_t r, g, b;
    unpack_rgb(0x00FF0080, &r, &g, &b);
    ASSERT_EQ(r, 0xFF);
    ASSERT_EQ(g, 0x00);
    ASSERT_EQ(b, 0x80);
}

TEST(test_extract_bits_middle) {
    ASSERT_EQ(extract_bits(0xABCD, 4, 8), (uint32_t)0xBC);
}

TEST(test_extract_bits_low) {
    ASSERT_EQ(extract_bits(0xFF, 0, 4), (uint32_t)0x0F);
}

TEST(test_extract_bits_high) {
    ASSERT_EQ(extract_bits(0xF000, 12, 4), (uint32_t)0x0F);
}

int main(void) {
    RUN_TEST(test_pack_rgb);
    RUN_TEST(test_pack_rgb_white);
    RUN_TEST(test_pack_rgb_black);
    RUN_TEST(test_unpack_roundtrip);
    RUN_TEST(test_unpack_known);
    RUN_TEST(test_extract_bits_middle);
    RUN_TEST(test_extract_bits_low);
    RUN_TEST(test_extract_bits_high);
    TEST_REPORT();
}
