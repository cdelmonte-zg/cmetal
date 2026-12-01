// strings2_test.c - Tests for strings2.c

#include "cmetal_exercise.h"

TEST(test_basic_split) {
    const char *cursor = "hello,world,foo";
    char tok[64];

    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "hello");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "world");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "foo");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 0);
}

TEST(test_empty_tokens) {
    const char *cursor = "a,,b";
    char tok[64];

    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "a");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "b");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 0);
}

TEST(test_no_delimiter) {
    const char *cursor = "single";
    char tok[64];

    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "single");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 0);
}

TEST(test_trailing_delimiter) {
    const char *cursor = "a,b,";
    char tok[64];

    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "a");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "b");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 0);
}

TEST(test_leading_delimiter) {
    const char *cursor = ",x";
    char tok[64];

    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "x");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 0);
}

TEST(test_small_buffer) {
    const char *cursor = "longtoken,short";
    char tok[5];

    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    /* "longtoken" is truncated to 4 characters. */
    ASSERT_STR_EQ(tok, "long");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 1);
    ASSERT_STR_EQ(tok, "shor");
    ASSERT_EQ(next_token(&cursor, ',', tok, sizeof(tok)), 0);
}

int main(void) {
    RUN_TEST(test_basic_split);
    RUN_TEST(test_empty_tokens);
    RUN_TEST(test_no_delimiter);
    RUN_TEST(test_trailing_delimiter);
    RUN_TEST(test_leading_delimiter);
    RUN_TEST(test_small_buffer);
    TEST_REPORT();
}
