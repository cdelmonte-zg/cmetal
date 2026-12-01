// ub_lab6_test.c - Tests for ub_lab6.c

#include "cmetal_exercise.h"

TEST(test_count_char_basic) {
    ASSERT_EQ(count_char("hello", 'l'), 2);
    ASSERT_EQ(count_char("hello", 'h'), 1);
    ASSERT_EQ(count_char("hello", 'z'), 0);
}

TEST(test_count_char_empty) {
    ASSERT_EQ(count_char("", 'a'), 0);
}

TEST(test_find_last_basic) {
    int data[] = {10, 20, 30, 20, 40};
    ASSERT_EQ(find_last_index(data, 5, 20), 3);
    ASSERT_EQ(find_last_index(data, 5, 10), 0);
    ASSERT_EQ(find_last_index(data, 5, 40), 4);
}

TEST(test_find_last_not_found) {
    int data[] = {1, 2, 3};
    ASSERT_EQ(find_last_index(data, 3, 99), -1);
}

TEST(test_my_strdup_basic) {
    char *s = my_strdup("hello");
    ASSERT(s != NULL);
    ASSERT_STR_EQ(s, "hello");
    free(s);
}

TEST(test_my_strdup_empty) {
    char *s = my_strdup("");
    ASSERT(s != NULL);
    ASSERT_STR_EQ(s, "");
    free(s);
}

int main(void) {
    RUN_TEST(test_count_char_basic);
    RUN_TEST(test_count_char_empty);
    RUN_TEST(test_find_last_basic);
    RUN_TEST(test_find_last_not_found);
    RUN_TEST(test_my_strdup_basic);
    RUN_TEST(test_my_strdup_empty);
    TEST_REPORT();
}
