// memory1_test.c - Tests for memory1.c

#include "cmetal_exercise.h"

TEST(test_create) {
    StringList *list = stringlist_new(2);
    ASSERT(list != NULL);
    ASSERT(list->items != NULL);
    stringlist_free(list);
}

TEST(test_add_and_grow) {
    StringList *list = stringlist_new(2);
    stringlist_add(list, "alpha");
    stringlist_add(list, "beta");
    ASSERT_EQ(list->count, 2);

    /* The capacity is 2, so this call makes the list grow. */
    stringlist_add(list, "gamma");
    ASSERT_EQ(list->count, 3);

    ASSERT_STR_EQ(list->items[0], "alpha");
    ASSERT_STR_EQ(list->items[1], "beta");
    ASSERT_STR_EQ(list->items[2], "gamma");

    stringlist_free(list);
}

TEST(test_first_allocation_failure) {
    cmetal_fail_next_alloc();
    ASSERT(stringlist_new(2) == NULL);
}

TEST(test_second_allocation_failure) {
    /* The first allocation succeeds. The second one fails. */
    cmetal_allocs_until_fail = 1;
    ASSERT(stringlist_new(2) == NULL);
}

int main(void) {
    RUN_TEST(test_create);
    RUN_TEST(test_add_and_grow);
    RUN_TEST(test_first_allocation_failure);
    RUN_TEST(test_second_allocation_failure);
    TEST_REPORT();
}
