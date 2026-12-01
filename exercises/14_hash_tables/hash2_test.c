// hash2_test.c - Tests for hash2.c

#include "cmetal_exercise.h"

TEST(test_put_and_get) {
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "cpu", 4), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "cpu", &v), 0);
    ASSERT_EQ(v, 4);
}

TEST(test_update_existing_key) {
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "cpu", 4), 0);
    ASSERT_EQ(table_put(&t, "cpu", 8), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "cpu", &v), 0);
    ASSERT_EQ(v, 8);
}

TEST(test_colliding_keys_both_found) {
    /* "size" and "time" have home slot 4, so "time" is in
     * another slot. */
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "size", 1), 0);
    ASSERT_EQ(table_put(&t, "time", 2), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "size", &v), 0);
    ASSERT_EQ(v, 1);
    ASSERT_EQ(table_get(&t, "time", &v), 0);
    ASSERT_EQ(v, 2);
}

TEST(test_three_keys_with_one_home_slot) {
    /* "port", "path" and "name" have home slot 6. The table
     * has slots 0 to 7. */
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "port", 1), 0);
    ASSERT_EQ(table_put(&t, "path", 2), 0);
    ASSERT_EQ(table_put(&t, "name", 3), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "name", &v), 0);
    ASSERT_EQ(v, 3);
}

TEST(test_missing_key) {
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "size", 1), 0);
    int v = 99;
    ASSERT_EQ(table_get(&t, "nope", &v), -1);
    ASSERT_EQ(v, 99); /* v is unchanged */
}

TEST(test_full_table_rejects) {
    Table t;
    table_init(&t);
    const char *keys[TABLE_CAPACITY] = {"a", "b", "c", "d",
                                        "e", "f", "g", "h"};
    for (int i = 0; i < TABLE_CAPACITY; i++) {
        ASSERT_EQ(table_put(&t, keys[i], i), 0);
    }
    ASSERT_EQ(table_put(&t, "overflow", 9), -1);
    /* The table still finds every key. */
    int v = 0;
    for (int i = 0; i < TABLE_CAPACITY; i++) {
        ASSERT_EQ(table_get(&t, keys[i], &v), 0);
        ASSERT_EQ(v, i);
    }
}

int main(void) {
    RUN_TEST(test_put_and_get);
    RUN_TEST(test_update_existing_key);
    RUN_TEST(test_colliding_keys_both_found);
    RUN_TEST(test_three_keys_with_one_home_slot);
    RUN_TEST(test_missing_key);
    RUN_TEST(test_full_table_rejects);
    TEST_REPORT();
}
