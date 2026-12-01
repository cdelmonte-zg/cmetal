// encodings2_test.c - Tests for encodings2.c

#include "cmetal_exercise.h"

TEST(test_encode_known_bytes) {
    uint8_t buf[5];
    ASSERT_EQ(varint_encode(127, buf), 1u);
    ASSERT_EQ(buf[0], 0x7F);
    ASSERT_EQ(varint_encode(128, buf), 2u);
    ASSERT_EQ(buf[0], 0x80);
    ASSERT_EQ(buf[1], 0x01);
}

TEST(test_roundtrip) {
    const uint32_t cases[] = {0, 1, 127, 128, 300, 16384,
                              0xDEADBEEF, UINT32_MAX};
    size_t count = sizeof(cases) / sizeof(cases[0]);
    for (size_t i = 0; i < count; i++) {
        uint8_t buf[5];
        uint32_t v = 0;
        size_t n = varint_encode(cases[i], buf);
        ASSERT_EQ(varint_decode(buf, n, &v), n);
        ASSERT_EQ(v, cases[i]);
    }
}

TEST(test_max_value_is_five_bytes) {
    uint8_t buf[5];
    uint32_t v = 0;
    ASSERT_EQ(varint_encode(UINT32_MAX, buf), 5u);
    ASSERT_EQ(buf[4], 0x0F);
    ASSERT_EQ(varint_decode(buf, 5, &v), 5u);
    ASSERT_EQ(v, UINT32_MAX);
}

TEST(test_truncated_is_rejected) {
    /* The last of the 2 bytes has its high bit set, so the
     * varint is not complete. varint_decode must return 0 and
     * must not change v. */
    const uint8_t buf[8] = {0x80, 0x80, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00};
    uint32_t v = 99;
    ASSERT_EQ(varint_decode(buf, 2, &v), 0u);
    ASSERT_EQ(v, 99u);
}

TEST(test_value_over_32_bits_is_rejected) {
    /* The 5th byte holds 7 bits of value. Only 4 of them fit
     * in a uint32_t. */
    const uint8_t buf[5] = {0xFF, 0xFF, 0xFF, 0xFF, 0x7F};
    uint32_t v = 99;
    ASSERT_EQ(varint_decode(buf, 5, &v), 0u);
    ASSERT_EQ(v, 99u);
}

TEST(test_six_byte_varint_is_rejected) {
    /* A uint32_t never needs more than 5 bytes. The 5th byte
     * here has its high bit set, so the input is not valid. */
    const uint8_t buf[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01};
    uint32_t v = 99;
    ASSERT_EQ(varint_decode(buf, 6, &v), 0u);
    ASSERT_EQ(v, 99u);
}

int main(void) {
    RUN_TEST(test_encode_known_bytes);
    RUN_TEST(test_roundtrip);
    RUN_TEST(test_max_value_is_five_bytes);
    RUN_TEST(test_truncated_is_rejected);
    RUN_TEST(test_value_over_32_bits_is_rejected);
    RUN_TEST(test_six_byte_varint_is_rejected);
    TEST_REPORT();
}
