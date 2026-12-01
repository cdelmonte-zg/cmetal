// ub4_test.c - Tests for ub4.c

#include "cmetal_exercise.h"

TEST(test_basic_greeting) {
    char *g = make_greeting("Ada");
    ASSERT(g != NULL);
    ASSERT_STR_EQ(g, "Hello, Ada!");
    free(g);
}

TEST(test_two_calls_are_independent) {
    /* A static buffer survives the return, but the second
     * call would overwrite the first greeting. Each call
     * must return its own string. */
    char *a = make_greeting("Ada");
    char *b = make_greeting("Grace");
    ASSERT(a != NULL);
    ASSERT(b != NULL);
    ASSERT_STR_EQ(a, "Hello, Ada!");
    ASSERT_STR_EQ(b, "Hello, Grace!");
    ASSERT(a != b);
    free(a);
    free(b);
}

TEST(test_empty_name) {
    char *g = make_greeting("");
    ASSERT(g != NULL);
    ASSERT_STR_EQ(g, "Hello, !");
    free(g);
}

TEST(test_long_name) {
    /* The name is 32 KiB long. No fixed-size buffer is large
     * enough: the allocation must fit the greeting. */
    size_t name_len = 32u * 1024u;
    char *name = malloc(name_len + 1);
    ASSERT(name != NULL);
    memset(name, 'x', name_len);
    name[name_len] = '\0';

    char *g = make_greeting(name);
    ASSERT(g != NULL);
    ASSERT_EQ(strlen(g), strlen("Hello, !") + name_len);
    free(g);
    free(name);
}

int main(void) {
    RUN_TEST(test_basic_greeting);
    RUN_TEST(test_two_calls_are_independent);
    RUN_TEST(test_empty_name);
    RUN_TEST(test_long_name);
    TEST_REPORT();
}
