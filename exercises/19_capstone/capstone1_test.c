// capstone1_test.c - Tests for capstone1.c

#include "cmetal_exercise.h"

TEST(test_layout_is_exact) {
    /* The bits of 1.5 are 0x3FF8000000000000. */
    static const double consts[] = { 1.5 };
    static const uint8_t code[] = { 1, 0, 0 };
    Chunk c = { consts, 1, code, sizeof(code) };
    uint8_t buf[64];
    long written = chunk_write(&c, buf, sizeof(buf));
    ASSERT_EQ(written, 23L); /* 8 + 8 + 4 + 3 bytes */
    static const uint8_t expected[] = {
        /* the bytes "CMBC" */
        'C', 'M', 'B', 'C',
        /* version 1 */
        0x01, 0x00,
        /* const_count 1 */
        0x01, 0x00,
        /* the constant 1.5 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x3F,
        /* code_len 3 */
        0x03, 0x00, 0x00, 0x00,
        /* the code */
        1, 0, 0
    };
    ASSERT_EQ(memcmp(buf, expected, sizeof(expected)), 0);
}

TEST(test_exact_capacity_is_accepted) {
    static const double consts[] = { 2.0, 3.0 };
    static const uint8_t code[] = { 1, 0, 1, 1, 2, 0 };
    Chunk c = { consts, 2, code, sizeof(code) };
    uint8_t buf[64];
    size_t needed = 8 + 2 * 8 + 4 + sizeof(code);
    ASSERT_EQ(chunk_write(&c, buf, needed), (long)needed);
}

TEST(test_small_capacity_is_refused) {
    /* The capacity is one byte less than the chunk needs.
     * chunk_write must return -1. The real buffer is larger,
     * so a wrong answer does not write out of bounds here. */
    static const double consts[] = { 2.0, 3.0 };
    static const uint8_t code[] = { 1, 0, 1, 1, 2, 0 };
    Chunk c = { consts, 2, code, sizeof(code) };
    uint8_t buf[64];
    size_t needed = 8 + 2 * 8 + 4 + sizeof(code);
    ASSERT_EQ(chunk_write(&c, buf, needed - 1), -1L);
    /* The capacity holds everything except the code. */
    ASSERT_EQ(chunk_write(&c, buf, 8 + 2 * 8 + 4), -1L);
}

TEST(test_oversized_counts_are_refused) {
    static const uint8_t code[] = { 0 };
    Chunk c = { NULL, (size_t)UINT16_MAX + 1, code, 1 };
    uint8_t buf[64];
    ASSERT_EQ(chunk_write(&c, buf, sizeof(buf)), -1L);
}

int main(void) {
    RUN_TEST(test_layout_is_exact);
    RUN_TEST(test_exact_capacity_is_accepted);
    RUN_TEST(test_small_capacity_is_refused);
    RUN_TEST(test_oversized_counts_are_refused);
    TEST_REPORT();
}
