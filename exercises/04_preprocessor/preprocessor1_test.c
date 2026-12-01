// preprocessor1_test.c - Tests for preprocessor1.c

#include "cmetal_exercise.h"

TEST(test_stringify) {
    ASSERT_STR_EQ(STRINGIFY(hello), "hello");
    ASSERT_STR_EQ(STRINGIFY(foo_bar), "foo_bar");
}

TEST(test_concat) {
    int foobar = 42;
    ASSERT_EQ(CONCAT(foo, bar), 42);

    int test123 = 99;
    ASSERT_EQ(CONCAT(test, 123), 99);
}

TEST(test_format_var) {
    int some_var = 7;
    char buf[64];
    FORMAT_VAR(buf, sizeof buf, some_var);
    ASSERT_STR_EQ(buf, "some_var = 7");
}

int main(void) {
    RUN_TEST(test_stringify);
    RUN_TEST(test_concat);
    RUN_TEST(test_format_var);
    TEST_REPORT();
}
