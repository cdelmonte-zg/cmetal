// hash5_test.c - Tests for hash5.c

#include "cmetal_exercise.h"

TEST(test_same_contents_same_pointer) {
    Pool p;
    pool_init(&p);
    const char *a = pool_intern(&p, "port");
    const char *b = pool_intern(&p, "port");
    ASSERT(a != NULL);
    ASSERT(a == b); /* The two pointers are the same. */
    ASSERT_STR_EQ(a, "port");
    pool_free(&p);
}

TEST(test_distinct_contents_distinct_pointers) {
    Pool p;
    pool_init(&p);
    const char *a = pool_intern(&p, "port");
    const char *b = pool_intern(&p, "path");
    ASSERT(a != NULL);
    ASSERT(b != NULL);
    ASSERT(a != b);
    ASSERT_STR_EQ(a, "port");
    ASSERT_STR_EQ(b, "path");
    pool_free(&p);
}

TEST(test_string_survives_buffer_reuse) {
    /* The test writes another string into buf after
     * pool_intern. The interned string must not change. */
    Pool p;
    pool_init(&p);
    char buf[16];
    snprintf(buf, sizeof(buf), "user");
    const char *canonical = pool_intern(&p, buf);
    ASSERT(canonical != NULL);
    snprintf(buf, sizeof(buf), "gone");
    ASSERT_STR_EQ(canonical, "user");
    pool_free(&p);
}

TEST(test_failed_allocation_leaves_pool_untouched) {
    Pool p;
    pool_init(&p);
    const char *a = pool_intern(&p, "port");
    ASSERT(a != NULL);
    cmetal_fail_next_alloc();
    ASSERT(pool_intern(&p, "brand-new") == NULL);
    /* The pool still holds one string, the same as before. */
    ASSERT_EQ(p.count, 1);
    ASSERT(pool_intern(&p, "port") == a);
    ASSERT_EQ(p.count, 1);
    pool_free(&p);
}

int main(void) {
    RUN_TEST(test_same_contents_same_pointer);
    RUN_TEST(test_distinct_contents_distinct_pointers);
    RUN_TEST(test_string_survives_buffer_reuse);
    RUN_TEST(test_failed_allocation_leaves_pool_untouched);
    TEST_REPORT();
}
