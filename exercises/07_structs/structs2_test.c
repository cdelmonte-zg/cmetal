// structs2_test.c - Tests for structs2.c

#include "cmetal_exercise.h"

TEST(test_create_and_destroy) {
    Stack *s = stack_create(4);
    ASSERT(s != NULL);
    ASSERT_EQ(stack_size(s), 0);
    stack_destroy(s);
}

TEST(test_push_pop) {
    Stack *s = stack_create(4);
    ASSERT_EQ(stack_push(s, 10), 0);
    ASSERT_EQ(stack_push(s, 20), 0);
    ASSERT_EQ(stack_push(s, 30), 0);
    ASSERT_EQ(stack_size(s), 3);
    ASSERT_EQ(stack_pop(s), 30);
    ASSERT_EQ(stack_pop(s), 20);
    ASSERT_EQ(stack_pop(s), 10);
    ASSERT_EQ(stack_size(s), 0);
    stack_destroy(s);
}

TEST(test_peek) {
    Stack *s = stack_create(4);
    ASSERT_EQ(stack_peek(s), -1);
    ASSERT_EQ(stack_push(s, 42), 0);
    ASSERT_EQ(stack_peek(s), 42);
    ASSERT_EQ(stack_size(s), 1);
    stack_destroy(s);
}

TEST(test_empty_pop) {
    Stack *s = stack_create(4);
    /* A pop from an empty stack returns -1. */
    ASSERT_EQ(stack_pop(s), -1);
    ASSERT_EQ(stack_size(s), 0);
    stack_destroy(s);
}

TEST(test_growth) {
    Stack *s = stack_create(2);
    /* 20 pushes exceed the initial capacity. Each push must
     * return 0. */
    for (int i = 0; i < 20; i++) {
        ASSERT_EQ(stack_push(s, i * 10), 0);
    }
    ASSERT_EQ(stack_size(s), 20);
    ASSERT_EQ(stack_pop(s), 190);
    ASSERT_EQ(stack_pop(s), 180);
    stack_destroy(s);
}

TEST(test_push_failure_leaves_stack_untouched) {
    Stack *s = stack_create(2);
    ASSERT_EQ(stack_push(s, 1), 0);
    ASSERT_EQ(stack_push(s, 2), 0);
    cmetal_fail_next_alloc();  /* the next allocation fails */
    ASSERT_EQ(stack_push(s, 3), -1);
    ASSERT_EQ(stack_size(s), 2);
    ASSERT_EQ(stack_peek(s), 2);
    /* The stack must still work after the failed push. */
    ASSERT_EQ(stack_push(s, 3), 0);
    ASSERT_EQ(stack_push(s, 4), 0);
    ASSERT_EQ(stack_push(s, 5), 0);
    ASSERT_EQ(stack_pop(s), 5);
    ASSERT_EQ(stack_pop(s), 4);
    ASSERT_EQ(stack_pop(s), 3);
    ASSERT_EQ(stack_pop(s), 2);
    ASSERT_EQ(stack_pop(s), 1);
    stack_destroy(s);
}

TEST(test_create_needs_a_capacity) {
    ASSERT(stack_create(0) == NULL);
    ASSERT(stack_create(-1) == NULL);
}

int main(void) {
    RUN_TEST(test_create_and_destroy);
    RUN_TEST(test_create_needs_a_capacity);
    RUN_TEST(test_push_pop);
    RUN_TEST(test_peek);
    RUN_TEST(test_empty_pop);
    RUN_TEST(test_growth);
    RUN_TEST(test_push_failure_leaves_stack_untouched);
    TEST_REPORT();
}
