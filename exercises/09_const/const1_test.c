// const1_test.c - Tests for const1.c

#include "cmetal_exercise.h"

TEST(test_string_length_basic) {
    const char *s = "hello";
    ASSERT(string_length(s) == 5);
}

TEST(test_string_length_empty) {
    const char *s = "";
    ASSERT(string_length(s) == 0);
}

TEST(test_string_length_literal) {
    ASSERT(string_length("abcdef") == 6);
}

TEST(test_array_max_basic) {
    const int arr[] = {3, 7, 1, 9, 4};
    ASSERT_EQ(array_max(arr, 5), 9);
}

TEST(test_array_max_single) {
    const int arr[] = {42};
    ASSERT_EQ(array_max(arr, 1), 42);
}

TEST(test_array_max_negative) {
    const int arr[] = {-5, -2, -8, -1};
    ASSERT_EQ(array_max(arr, 4), -1);
}

TEST(test_print_person) {
    const struct person bob = {"Bob", 25};
    char buf[128];
    print_person(&bob, buf, sizeof(buf));
    ASSERT_STR_EQ(buf, "Bob is 25 years old");
}

int main(void) {
    RUN_TEST(test_string_length_basic);
    RUN_TEST(test_string_length_empty);
    RUN_TEST(test_string_length_literal);
    RUN_TEST(test_array_max_basic);
    RUN_TEST(test_array_max_single);
    RUN_TEST(test_array_max_negative);
    RUN_TEST(test_print_person);
    TEST_REPORT();
}
