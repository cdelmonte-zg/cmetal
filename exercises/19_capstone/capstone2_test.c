// capstone2_test.c - Tests for capstone2.c

#include "cmetal_exercise.h"

/* GOOD is a valid file with the constant 1.5 and 3 code
 * bytes. */
static const uint8_t GOOD[] = {
    'C', 'M', 'B', 'C', 0x01, 0x00, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x3F,
    0x03, 0x00, 0x00, 0x00,
    1, 0, 0
};

TEST(test_well_formed_file_parses) {
    ChunkView v;
    ASSERT_EQ(chunk_parse(GOOD, sizeof(GOOD), &v), PARSE_OK);
    ASSERT_EQ(v.const_count, 1);
    ASSERT(v.consts == GOOD + 8);
    ASSERT_EQ(v.code_len, 3u);
    ASSERT(v.code == GOOD + 20);
}

TEST(test_bad_magic_is_reported) {
    uint8_t file[sizeof(GOOD)];
    memcpy(file, GOOD, sizeof(GOOD));
    file[0] = 'X';
    ChunkView v;
    int rc = chunk_parse(file, sizeof(file), &v);
    ASSERT_EQ(rc, ERR_BAD_MAGIC);
}

TEST(test_unknown_version_is_reported) {
    /* A file of version 2 can have another layout. The
     * function must not read it as version 1. */
    uint8_t file[sizeof(GOOD)];
    memcpy(file, GOOD, sizeof(GOOD));
    file[4] = 0x02;
    ChunkView v;
    int rc = chunk_parse(file, sizeof(file), &v);
    ASSERT_EQ(rc, ERR_BAD_VERSION);
}

TEST(test_truncated_constants_are_reported) {
    /* The file declares 4 constants and holds 1. */
    uint8_t file[sizeof(GOOD)];
    memcpy(file, GOOD, sizeof(GOOD));
    file[6] = 0x04;
    ChunkView v;
    int rc = chunk_parse(file, sizeof(file), &v);
    ASSERT_EQ(rc, ERR_TRUNCATED);
}

TEST(test_truncated_code_is_reported) {
    /* The file declares more code bytes than it holds. */
    uint8_t file[sizeof(GOOD)];
    memcpy(file, GOOD, sizeof(GOOD));
    file[16] = 0xFF; /* code_len is now 255 */
    ChunkView v;
    int rc = chunk_parse(file, sizeof(file), &v);
    ASSERT_EQ(rc, ERR_TRUNCATED);
}

TEST(test_header_shorter_than_fixed_part_is_reported) {
    ChunkView v;
    ASSERT_EQ(chunk_parse(GOOD, 7, &v), ERR_TRUNCATED);
}

TEST(test_every_shorter_file_is_truncated) {
    /* The test cuts the valid file at every length. Each
     * copy is in a block of exactly that size, so that the
     * sanitizers see a read past its end. */
    for (size_t len = 0; len < sizeof(GOOD); len++) {
        uint8_t *file = malloc(len > 0 ? len : 1);
        ASSERT(file != NULL);
        memcpy(file, GOOD, len);
        ChunkView v;
        int rc = chunk_parse(file, len, &v);
        free(file);
        ASSERT_EQ(rc, ERR_TRUNCATED);
    }
}

TEST(test_one_byte_too_few) {
    /* The file declares one code byte more than it holds. */
    uint8_t file[sizeof(GOOD)];
    memcpy(file, GOOD, sizeof(GOOD));
    file[16] = 0x04;
    ChunkView v;
    int rc = chunk_parse(file, sizeof(file), &v);
    ASSERT_EQ(rc, ERR_TRUNCATED);
    /* The file declares one constant more than it holds. */
    memcpy(file, GOOD, sizeof(GOOD));
    file[6] = 0x02;
    rc = chunk_parse(file, sizeof(file), &v);
    ASSERT_EQ(rc, ERR_TRUNCATED);
}

TEST(test_bytes_after_the_code_are_ignored) {
    uint8_t file[sizeof(GOOD) + 2];
    memcpy(file, GOOD, sizeof(GOOD));
    file[sizeof(GOOD)] = 0xAA;
    file[sizeof(GOOD) + 1] = 0xBB;
    ChunkView v;
    ASSERT_EQ(chunk_parse(file, sizeof(file), &v), PARSE_OK);
    ASSERT_EQ(v.code_len, 3u);
    ASSERT(v.code == file + 20);
}

int main(void) {
    RUN_TEST(test_well_formed_file_parses);
    RUN_TEST(test_bad_magic_is_reported);
    RUN_TEST(test_unknown_version_is_reported);
    RUN_TEST(test_truncated_constants_are_reported);
    RUN_TEST(test_truncated_code_is_reported);
    RUN_TEST(test_header_shorter_than_fixed_part_is_reported);
    RUN_TEST(test_every_shorter_file_is_truncated);
    RUN_TEST(test_one_byte_too_few);
    RUN_TEST(test_bytes_after_the_code_are_ignored);
    TEST_REPORT();
}
