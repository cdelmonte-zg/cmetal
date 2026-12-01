// arena2_test.c - Tests for arena2.c

#include "cmetal_exercise.h"

TEST(test_growth_serves_more_than_one_block) {
    Arena a;
    ASSERT_EQ(arena_init(&a), 0);
    /* 5 requests of 40 bytes need several blocks of 64
     * bytes. Each pointer must be aligned and writable. */
    for (int i = 0; i < 5; i++) {
        char *p = arena_alloc(&a, 40);
        ASSERT(p != NULL);
        ASSERT_EQ((uintptr_t)p % ARENA_ALIGN, 0u);
        memset(p, i, 40);
    }
    arena_destroy(&a);
}

TEST(test_data_survives_growth) {
    Arena a;
    ASSERT_EQ(arena_init(&a), 0);
    char *first = arena_alloc(&a, 40);
    ASSERT(first != NULL);
    memset(first, 7, 40);
    /* This request needs a new block. */
    ASSERT(arena_alloc(&a, 40) != NULL);
    /* The data in the first block must be unchanged. */
    for (int i = 0; i < 40; i++) {
        ASSERT_EQ(first[i], 7);
    }
    /* The list holds both blocks, so that arena_destroy can
     * free them. */
    ASSERT(a.head != NULL);
    ASSERT(a.head->next != NULL);
    arena_destroy(&a);
}

TEST(test_oversized_request_refused) {
    Arena a;
    ASSERT_EQ(arena_init(&a), 0);
    ASSERT(arena_alloc(&a, ARENA_BLOCK_SIZE + 1) == NULL);
    ASSERT(arena_alloc(&a, 16) != NULL); /* The arena works. */
    arena_destroy(&a);
}

TEST(test_failed_growth_leaves_arena_usable) {
    Arena a;
    ASSERT_EQ(arena_init(&a), 0);
    /* 60 bytes almost fill the first block. */
    ASSERT(arena_alloc(&a, 60) != NULL);
    cmetal_fail_next_alloc();
    /* The allocation of the new block fails. */
    ASSERT(arena_alloc(&a, 40) == NULL);
    /* The next allocation succeeds, and the arena grows. */
    ASSERT(arena_alloc(&a, 40) != NULL);
    arena_destroy(&a);
}

int main(void) {
    RUN_TEST(test_growth_serves_more_than_one_block);
    RUN_TEST(test_data_survives_growth);
    RUN_TEST(test_oversized_request_refused);
    RUN_TEST(test_failed_growth_leaves_arena_usable);
    TEST_REPORT();
}
