// arena3_test.c - Tests for arena3.c

#include "cmetal_exercise.h"

TEST(test_value_is_extracted) {
    Arena scratch;
    ASSERT_EQ(arena_init(&scratch, 256), 0);
    char *value = handle_request(&scratch, "user=admin");
    ASSERT(value != NULL);
    ASSERT_STR_EQ(value, "admin");
    free(value);
    arena_destroy(&scratch);
}

TEST(test_value_is_outside_the_arena) {
    /* The returned value must not be in the scratch arena. */
    Arena scratch;
    ASSERT_EQ(arena_init(&scratch, 256), 0);
    char *value = handle_request(&scratch, "key=payload");
    ASSERT(value != NULL);
    ASSERT(!arena_owns(&scratch, value));
    arena_destroy(&scratch);
    /* The value is still valid after arena_destroy. */
    ASSERT_STR_EQ(value, "payload");
    free(value);
}

TEST(test_missing_equals_is_rejected) {
    Arena scratch;
    ASSERT_EQ(arena_init(&scratch, 256), 0);
    char *value = handle_request(&scratch, "no delimiter here");
    ASSERT(value == NULL);
    ASSERT(handle_request(&scratch, "") == NULL);
    arena_destroy(&scratch);
}

TEST(test_empty_value_is_valid) {
    Arena scratch;
    ASSERT_EQ(arena_init(&scratch, 256), 0);
    char *value = handle_request(&scratch, "key=");
    ASSERT(value != NULL);
    ASSERT_STR_EQ(value, "");
    free(value);
    arena_destroy(&scratch);
}

TEST(test_allocation_failure_returns_null) {
    Arena scratch;
    ASSERT_EQ(arena_init(&scratch, 256), 0);
    cmetal_fail_next_alloc();
    ASSERT(handle_request(&scratch, "key=value") == NULL);
    arena_destroy(&scratch);
}

TEST(test_invalid_name_is_rejected) {
    Arena scratch;
    ASSERT_EQ(arena_init(&scratch, 256), 0);
    ASSERT(handle_request(&scratch, "bad name=1") == NULL);
    ASSERT(handle_request(&scratch, "=1") == NULL);
    char *value = handle_request(&scratch, "max_size_2=64");
    ASSERT(value != NULL);
    ASSERT_STR_EQ(value, "64");
    free(value);
    arena_destroy(&scratch);
}

int main(void) {
    RUN_TEST(test_value_is_extracted);
    RUN_TEST(test_value_is_outside_the_arena);
    RUN_TEST(test_missing_equals_is_rejected);
    RUN_TEST(test_empty_value_is_valid);
    RUN_TEST(test_invalid_name_is_rejected);
    RUN_TEST(test_allocation_failure_returns_null);
    TEST_REPORT();
}
