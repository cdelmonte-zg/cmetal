// strings1_test.c - Tests for strings1.c

#include "cmetal_exercise.h"

TEST(test_normal_concat) {
    char buf[32] = "Hello";
    int rc = safe_strcat(buf, sizeof(buf), ", world!");
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(buf, "Hello, world!");
}

TEST(test_empty_src) {
    char buf[16] = "Hello";
    int rc = safe_strcat(buf, sizeof(buf), "");
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(buf, "Hello");
}

TEST(test_empty_dst) {
    char buf[8] = "";
    int rc = safe_strcat(buf, sizeof(buf), "Hi");
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(buf, "Hi");
}

TEST(test_exact_fit) {
    /* buf has 6 bytes: 5 characters and the terminator. */
    char buf[6] = "He";
    /* "He" + "llo" fills the buffer exactly. */
    int rc = safe_strcat(buf, sizeof(buf), "llo");
    ASSERT_EQ(rc, 0);
    ASSERT_STR_EQ(buf, "Hello");
}

TEST(test_overflow_truncates) {
    char buf[8] = "Hello";
    /* buf has 8 bytes and "Hello" uses 5. Two more
     * characters and the terminator fit. */
    int rc = safe_strcat(buf, sizeof(buf), "!!!");
    ASSERT_EQ(rc, -1);
    /* The result is truncated to "Hello!!". */
    ASSERT_STR_EQ(buf, "Hello!!");
}

TEST(test_no_room_at_all) {
    char buf[6] = "Hello";
    /* The buffer is already full. */
    int rc = safe_strcat(buf, sizeof(buf), "X");
    ASSERT_EQ(rc, -1);
    ASSERT_STR_EQ(buf, "Hello");
}

int main(void) {
    RUN_TEST(test_normal_concat);
    RUN_TEST(test_empty_src);
    RUN_TEST(test_empty_dst);
    RUN_TEST(test_exact_fit);
    RUN_TEST(test_overflow_truncates);
    RUN_TEST(test_no_room_at_all);
    TEST_REPORT();
}
