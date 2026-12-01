// capstone3_test.c - Tests for capstone3.c

#include "cmetal_exercise.h"

static const uint8_t GOOD[] = {
    'C', 'M', 'B', 'C', 0x01, 0x00, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x3F,
    0x03, 0x00, 0x00, 0x00,
    1, 0, 0
};

TEST(test_load_decodes_the_chunk) {
    Chunk c = { NULL, 0, NULL, 0 };
    ASSERT_EQ(chunk_load(GOOD, sizeof(GOOD), &c), LOAD_OK);
    ASSERT_EQ(c.const_count, 1u);
    ASSERT(c.consts[0] == 1.5);
    ASSERT_EQ(c.code_len, 3u);
    ASSERT_EQ(c.code[0], 1);
    chunk_free(&c);
}

TEST(test_loaded_chunk_is_independent_of_the_buffer) {
    /* The test loads a chunk and then overwrites the buffer.
     * The chunk must not change. */
    uint8_t buf[sizeof(GOOD)];
    memcpy(buf, GOOD, sizeof(GOOD));
    Chunk c = { NULL, 0, NULL, 0 };
    ASSERT_EQ(chunk_load(buf, sizeof(buf), &c), LOAD_OK);
    memset(buf, 0xAA, sizeof(buf));
    ASSERT(c.consts[0] == 1.5);
    ASSERT_EQ(c.code[0], 1);
    ASSERT_EQ(c.code[1], 0);
    ASSERT_EQ(c.code[2], 0);
    chunk_free(&c);
}

TEST(test_bad_files_are_reported) {
    uint8_t file[sizeof(GOOD)];
    memcpy(file, GOOD, sizeof(GOOD));
    file[0] = 'X';
    Chunk c = { NULL, 0, NULL, 0 };
    int rc = chunk_load(file, sizeof(file), &c);
    ASSERT_EQ(rc, ERR_BAD_MAGIC);
    memcpy(file, GOOD, sizeof(GOOD));
    file[16] = 0xFF; /* code_len is now 255 */
    rc = chunk_load(file, sizeof(file), &c);
    ASSERT_EQ(rc, ERR_TRUNCATED);
}

TEST(test_first_allocation_failure) {
    Chunk c = { NULL, 0, NULL, 0 };
    cmetal_fail_next_alloc();
    ASSERT_EQ(chunk_load(GOOD, sizeof(GOOD), &c), ERR_ALLOC);
    ASSERT(c.consts == NULL);
    ASSERT(c.code == NULL);
    cmetal_alloc_reset();
}

TEST(test_second_allocation_failure) {
    /* The first allocation succeeds and the second one fails.
     * chunk_load must free the constants and must not change
     * the chunk. The test never follows the two pointers of
     * sentinel: it only compares them. */
    Chunk sentinel = {
        (double *)(uintptr_t)0x1, 7,
        (uint8_t *)(uintptr_t)0x2, 9
    };
    Chunk c = sentinel;
    cmetal_allocs_until_fail = 1;
    ASSERT_EQ(chunk_load(GOOD, sizeof(GOOD), &c), ERR_ALLOC);
    ASSERT(c.consts == sentinel.consts);
    ASSERT_EQ(c.const_count, sentinel.const_count);
    ASSERT(c.code == sentinel.code);
    ASSERT_EQ(c.code_len, sentinel.code_len);
    cmetal_alloc_reset();
}

TEST(test_empty_chunk_is_a_valid_file) {
    /* A file with no constants and no code is valid. */
    static const uint8_t empty[] = {
        'C', 'M', 'B', 'C', 0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };
    Chunk c = { NULL, 0, NULL, 0 };
    /* An empty chunk needs no memory. The test makes the next
     * allocation fail: chunk_load must not notice. */
    cmetal_fail_next_alloc();
    ASSERT_EQ(chunk_load(empty, sizeof(empty), &c), LOAD_OK);
    ASSERT_EQ(c.const_count, 0u);
    ASSERT_EQ(c.code_len, 0u);
    chunk_free(&c);
}

int main(void) {
    RUN_TEST(test_load_decodes_the_chunk);
    RUN_TEST(test_loaded_chunk_is_independent_of_the_buffer);
    RUN_TEST(test_bad_files_are_reported);
    RUN_TEST(test_first_allocation_failure);
    RUN_TEST(test_second_allocation_failure);
    RUN_TEST(test_empty_chunk_is_a_valid_file);
    TEST_REPORT();
}
