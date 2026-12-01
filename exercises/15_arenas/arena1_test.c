// arena1_test.c - Tests for arena1.c

#include "cmetal_exercise.h"

TEST(test_allocations_are_aligned) {
    Arena a;
    ASSERT_EQ(arena_init(&a, 256), 0);
    /* A request of an odd size must leave the next pointer
     * aligned. */
    for (int i = 0; i < 5; i++) {
        void *p = arena_alloc(&a, 3);
        ASSERT(p != NULL);
        ASSERT_EQ((uintptr_t)p % ARENA_ALIGN, 0u);
    }
    arena_destroy(&a);
}

TEST(test_exhaustion_returns_null) {
    Arena a;
    ASSERT_EQ(arena_init(&a, 64), 0);
    /* 128 bytes are more than the arena has. */
    ASSERT(arena_alloc(&a, 128) == NULL);
    void *p = arena_alloc(&a, 32);
    ASSERT(p != NULL); /* The arena still works. */
    /* 64 bytes are more than the arena has left. */
    ASSERT(arena_alloc(&a, 64) == NULL);
    arena_destroy(&a);
}

TEST(test_alignment_uses_space) {
    /* The first allocation ends one byte after an aligned
     * offset. The next one starts at the next aligned
     * offset, so less than half of the block is left. */
    Arena a;
    ASSERT_EQ(arena_init(&a, 4 * ARENA_ALIGN), 0);
    ASSERT(arena_alloc(&a, 2 * ARENA_ALIGN + 1) != NULL);
    ASSERT(arena_alloc(&a, ARENA_ALIGN + 1) == NULL);
    ASSERT(arena_alloc(&a, ARENA_ALIGN) != NULL);
    arena_destroy(&a);
}

TEST(test_block_size_is_not_a_multiple) {
    /* The size of this block is not a multiple of
     * ARENA_ALIGN. After the first allocation, no aligned
     * offset is left inside the block. */
    Arena a;
    size_t capacity = 2 * ARENA_ALIGN + ARENA_ALIGN / 2;
    ASSERT_EQ(arena_init(&a, capacity), 0);
    ASSERT(arena_alloc(&a, 2 * ARENA_ALIGN + 1) != NULL);
    ASSERT(arena_alloc(&a, 1) == NULL);
    arena_destroy(&a);
}

TEST(test_reset_recycles_everything) {
    Arena a;
    ASSERT_EQ(arena_init(&a, 64), 0);
    ASSERT(arena_alloc(&a, 48) != NULL);
    /* The arena is full. */
    ASSERT(arena_alloc(&a, 48) == NULL);
    arena_reset(&a);
    /* After arena_reset the whole block is free again. */
    ASSERT(arena_alloc(&a, 48) != NULL);
    arena_destroy(&a);
}

TEST(test_huge_request_returns_null) {
    /* A request of SIZE_MAX bytes can never fit. arena_alloc
     * must return NULL. */
    Arena a;
    ASSERT_EQ(arena_init(&a, 64), 0);
    ASSERT(arena_alloc(&a, 16) != NULL);
    ASSERT(arena_alloc(&a, SIZE_MAX) == NULL);
    arena_destroy(&a);
}

TEST(test_init_failure_is_reported) {
    Arena a;
    cmetal_fail_next_alloc();
    ASSERT_EQ(arena_init(&a, 64), -1);
}

int main(void) {
    RUN_TEST(test_allocations_are_aligned);
    RUN_TEST(test_exhaustion_returns_null);
    RUN_TEST(test_alignment_uses_space);
    RUN_TEST(test_block_size_is_not_a_multiple);
    RUN_TEST(test_reset_recycles_everything);
    RUN_TEST(test_huge_request_returns_null);
    RUN_TEST(test_init_failure_is_reported);
    TEST_REPORT();
}
