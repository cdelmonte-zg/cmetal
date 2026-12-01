// error_handling3_test.c - Tests for error_handling3.c

#include "cmetal_exercise.h"

TEST(test_parse_valid) {
    struct error err;
    char key[32], value[32];
    int rc = parse_config_line("name=alice", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(key, "name");
    ASSERT_STR_EQ(value, "alice");
}

TEST(test_parse_numeric_value) {
    struct error err;
    char key[32], value[32];
    int rc = parse_config_line("port=8080", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(key, "port");
    ASSERT_STR_EQ(value, "8080");
}

TEST(test_parse_empty_value) {
    struct error err;
    char key[32], value[32];
    int rc = parse_config_line("empty=", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(key, "empty");
    ASSERT_STR_EQ(value, "");
}

TEST(test_parse_null_input) {
    struct error err = {0};
    char key[32], value[32];
    int rc = parse_config_line(NULL, key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, -1);
    ASSERT_NE(err.code, 0);
    ASSERT_NE(err.message[0], '\0');
}

TEST(test_parse_missing_equals) {
    struct error err = {0};
    char key[32], value[32];
    int rc = parse_config_line("no-equals-here", key,
                               sizeof(key), value,
                               sizeof(value), &err);
    ASSERT_EQ(rc, -1);
    ASSERT_NE(err.code, 0);
    ASSERT_NE(err.message[0], '\0');
}

TEST(test_parse_key_too_long) {
    struct error err = {0};
    char key[4], value[32];
    /* The key "longkey" has 7 characters. key has 4 bytes. */
    int rc = parse_config_line("longkey=val", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, -1);
    ASSERT_NE(err.code, 0);
    ASSERT_NE(err.message[0], '\0');
}

TEST(test_parse_value_too_long) {
    struct error err = {0};
    char key[32], value[4];
    /* The value "longvalue" has 9 characters. value has 4
     * bytes. */
    int rc = parse_config_line("k=longvalue", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, -1);
    ASSERT_NE(err.code, 0);
    ASSERT_NE(err.message[0], '\0');
}

TEST(test_error_set_message) {
    struct error err;
    error_set(&err, 42, "failed at step %d: %s", 3,
              "bad input");
    ASSERT_EQ(err.code, 42);
    ASSERT_STR_EQ(err.message, "failed at step 3: bad input");
}

TEST(test_error_set_long_message_truncated) {
    struct error err;
    char big[600];
    memset(big, 'x', sizeof(big) - 1);
    big[sizeof(big) - 1] = '\0';
    error_set(&err, 7, "%s", big);
    ASSERT_EQ(err.code, 7);
    /* The message buffer has 256 bytes: 255 characters and
     * the terminator. */
    ASSERT_EQ(strlen(err.message), sizeof(err.message) - 1);
}

TEST(test_error_clear) {
    struct error err;
    error_set(&err, 1, "some error");
    error_clear(&err);
    ASSERT_EQ(err.code, 0);
    ASSERT_STR_EQ(err.message, "");
}

TEST(test_parse_key_fills_the_buffer) {
    struct error err;
    char key[4], value[32];
    /* "abc" and its terminator take the 4 bytes of key. */
    int rc = parse_config_line("abc=v", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(key, "abc");
    /* "abcd" leaves no room for the terminator. */
    rc = parse_config_line("abcd=v", key, sizeof(key),
                           value, sizeof(value), &err);
    ASSERT_EQ(rc, -1);
}

TEST(test_parse_value_fills_the_buffer) {
    struct error err;
    char key[32], value[4];
    int rc = parse_config_line("k=abc", key, sizeof(key),
                               value, sizeof(value), &err);
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(value, "abc");
    rc = parse_config_line("k=abcd", key, sizeof(key),
                           value, sizeof(value), &err);
    ASSERT_EQ(rc, -1);
}

int main(void) {
    RUN_TEST(test_parse_valid);
    RUN_TEST(test_parse_numeric_value);
    RUN_TEST(test_parse_empty_value);
    RUN_TEST(test_parse_null_input);
    RUN_TEST(test_parse_missing_equals);
    RUN_TEST(test_parse_key_too_long);
    RUN_TEST(test_parse_value_too_long);
    RUN_TEST(test_parse_key_fills_the_buffer);
    RUN_TEST(test_parse_value_fills_the_buffer);
    RUN_TEST(test_error_set_message);
    RUN_TEST(test_error_set_long_message_truncated);
    RUN_TEST(test_error_clear);
    TEST_REPORT();
}
