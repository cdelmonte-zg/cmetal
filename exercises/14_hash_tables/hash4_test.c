// hash4_test.c - Tests for hash4.c

#include "cmetal_exercise.h"

TEST(test_put_get_before_growth) {
    Table t;
    ASSERT_EQ(table_init(&t), 0);
    ASSERT_EQ(table_put(&t, "size", 1), 0);
    ASSERT_EQ(table_put(&t, "time", 2), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "size", &v), 0);
    ASSERT_EQ(v, 1);
    table_free(&t);
}

TEST(test_keys_survive_growth) {
    /* The 7th insert makes the table grow from 8 slots to
     * 16. The 7th key is "size": its home slot changes from
     * 4 to 12. */
    Table t;
    ASSERT_EQ(table_init(&t), 0);
    const char *keys[] = {"time", "port", "path", "name",
                          "user", "mode", "size"};
    for (int i = 0; i < 7; i++) {
        ASSERT_EQ(table_put(&t, keys[i], i), 0);
    }
    ASSERT_EQ(t.capacity, 16u);
    int v = 0;
    for (int i = 0; i < 7; i++) {
        ASSERT_EQ(table_get(&t, keys[i], &v), 0);
        ASSERT_EQ(v, i);
    }
    table_free(&t);
}

TEST(test_update_does_not_require_growth) {
    /* An update needs no new slot. It must not make the
     * table grow, and it must not fail. */
    Table t;
    ASSERT_EQ(table_init(&t), 0);
    const char *keys[] = {"size", "time", "port", "path",
                          "name", "user"};
    for (int i = 0; i < 6; i++) {
        ASSERT_EQ(table_put(&t, keys[i], i), 0);
    }
    cmetal_fail_next_alloc();
    ASSERT_EQ(table_put(&t, "size", 99), 0);
    cmetal_alloc_reset();
    ASSERT_EQ(t.capacity, 8u);
    int v = 0;
    ASSERT_EQ(table_get(&t, "size", &v), 0);
    ASSERT_EQ(v, 99);
    table_free(&t);
}

TEST(test_failed_growth_leaves_table_usable) {
    Table t;
    ASSERT_EQ(table_init(&t), 0);
    const char *keys[] = {"size", "time", "port", "path",
                          "name", "user"};
    for (int i = 0; i < 6; i++) {
        ASSERT_EQ(table_put(&t, keys[i], i), 0);
    }
    /* The 7th insert makes the table grow. That allocation
     * fails. */
    cmetal_fail_next_alloc();
    ASSERT_EQ(table_put(&t, "mode", 6), -1);
    ASSERT_EQ(t.capacity, 8u); /* The table is unchanged. */
    int v = 0;
    for (int i = 0; i < 6; i++) {
        ASSERT_EQ(table_get(&t, keys[i], &v), 0);
        ASSERT_EQ(v, i);
    }
    /* The table works again when the allocation succeeds. */
    ASSERT_EQ(table_put(&t, "mode", 6), 0);
    ASSERT_EQ(table_get(&t, "mode", &v), 0);
    ASSERT_EQ(v, 6);
    table_free(&t);
}

int main(void) {
    RUN_TEST(test_put_get_before_growth);
    RUN_TEST(test_keys_survive_growth);
    RUN_TEST(test_update_does_not_require_growth);
    RUN_TEST(test_failed_growth_leaves_table_usable);
    TEST_REPORT();
}
