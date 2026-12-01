// hash3_test.c - Tests for hash3.c

#include "cmetal_exercise.h"

TEST(test_delete_then_miss) {
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "cpu", 1), 0);
    ASSERT_EQ(table_delete(&t, "cpu"), 0);
    int v = 99;
    ASSERT_EQ(table_get(&t, "cpu", &v), -1);
    ASSERT_EQ(v, 99);
    /* "cpu" is no longer in the table. */
    ASSERT_EQ(table_delete(&t, "cpu"), -1);
}

TEST(test_other_key_survives_deletion) {
    /* "size" and "time" have home slot 4. The table must
     * still find "time" after it deletes "size". */
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "size", 1), 0);
    ASSERT_EQ(table_put(&t, "time", 2), 0);
    ASSERT_EQ(table_delete(&t, "size"), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "time", &v), 0);
    ASSERT_EQ(v, 2);
}

TEST(test_slot_is_reusable_after_delete) {
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "size", 1), 0);
    ASSERT_EQ(table_put(&t, "time", 2), 0);
    ASSERT_EQ(table_delete(&t, "size"), 0);
    /* "val" has the same home slot. */
    ASSERT_EQ(table_put(&t, "val", 3), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "val", &v), 0);
    ASSERT_EQ(v, 3);
    ASSERT_EQ(table_get(&t, "time", &v), 0);
    ASSERT_EQ(v, 2);
}

TEST(test_update_after_delete_keeps_one_copy) {
    /* "time" is in the table, after the slot of a removed
     * key. table_put must update "time", not store it a
     * second time. */
    Table t;
    table_init(&t);
    ASSERT_EQ(table_put(&t, "size", 1), 0);
    ASSERT_EQ(table_put(&t, "time", 2), 0);
    ASSERT_EQ(table_delete(&t, "size"), 0);
    ASSERT_EQ(table_put(&t, "time", 3), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "time", &v), 0);
    ASSERT_EQ(v, 3);
    /* One table_delete must remove "time" completely. */
    ASSERT_EQ(table_delete(&t, "time"), 0);
    ASSERT_EQ(table_get(&t, "time", &v), -1);
}

TEST(test_many_inserts_and_deletes) {
    /* The test inserts and deletes many keys. The table
     * never holds more than a few keys, so table_put must
     * never return -1. */
    Table t;
    table_init(&t);
    for (int i = 0; i < 20; i++) {
        ASSERT_EQ(table_put(&t, "key", i), 0);
        ASSERT_EQ(table_delete(&t, "key"), 0);
    }
    ASSERT_EQ(table_put(&t, "size", 7), 0);
    int v = 0;
    ASSERT_EQ(table_get(&t, "size", &v), 0);
    ASSERT_EQ(v, 7);
}

TEST(test_every_slot_was_used_once) {
    /* The test fills the table and then empties it. After
     * that no slot is in its first state, and the table
     * holds no key. A new key must still fit, and a search
     * for a missing key must end. */
    static const char *keys[] = {"k0", "k1", "k2", "k3",
                                 "k4", "k5", "k6", "k7"};
    Table t;
    table_init(&t);
    for (int i = 0; i < 8; i++) {
        ASSERT_EQ(table_put(&t, keys[i], i), 0);
    }
    for (int i = 0; i < 8; i++) {
        ASSERT_EQ(table_delete(&t, keys[i]), 0);
    }
    int v = 0;
    ASSERT_EQ(table_get(&t, "size", &v), -1);
    ASSERT_EQ(table_put(&t, "size", 7), 0);
    ASSERT_EQ(table_get(&t, "size", &v), 0);
    ASSERT_EQ(v, 7);
}

int main(void) {
    RUN_TEST(test_delete_then_miss);
    RUN_TEST(test_other_key_survives_deletion);
    RUN_TEST(test_slot_is_reusable_after_delete);
    RUN_TEST(test_update_after_delete_keeps_one_copy);
    RUN_TEST(test_many_inserts_and_deletes);
    RUN_TEST(test_every_slot_was_used_once);
    TEST_REPORT();
}
