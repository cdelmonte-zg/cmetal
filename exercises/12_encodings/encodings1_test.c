// encodings1_test.c - Tests for encodings1.c

#include "cmetal_exercise.h"

TEST(test_format_is_little_endian) {
    uint8_t buf[4] = {0};
    write_u32_le(buf, 0x12345678u);
    ASSERT_EQ(buf[0], 0x78);
    ASSERT_EQ(buf[1], 0x56);
    ASSERT_EQ(buf[2], 0x34);
    ASSERT_EQ(buf[3], 0x12);
}

TEST(test_read_known_bytes) {
    const uint8_t buf[4] = {0xEF, 0xBE, 0xAD, 0xDE};
    ASSERT_EQ(read_u32_le(buf), 0xDEADBEEFu);
}

TEST(test_roundtrip_boundaries) {
    uint8_t buf[4];
    write_u32_le(buf, 0u);
    ASSERT_EQ(read_u32_le(buf), 0u);
    write_u32_le(buf, UINT32_MAX);
    ASSERT_EQ(read_u32_le(buf), UINT32_MAX);
}

TEST(test_unaligned_offsets) {
    /* The functions must work at every offset in the frame,
     * aligned or not. */
    uint8_t frame[16];
    for (int off = 0; off < 5; off++) {
        write_u32_le(frame + off, 0xCAFEBABEu);
        ASSERT_EQ(read_u32_le(frame + off), 0xCAFEBABEu);
    }
}

int main(void) {
    RUN_TEST(test_format_is_little_endian);
    RUN_TEST(test_read_known_bytes);
    RUN_TEST(test_roundtrip_boundaries);
    RUN_TEST(test_unaligned_offsets);
    TEST_REPORT();
}
