// memory2_test.c - Tests for memory2.c

#include "cmetal_exercise.h"

TEST(test_create) {
    DynArray *da = dynarray_create(4);
    ASSERT(da != NULL);
    ASSERT(da->items != NULL);
    ASSERT_EQ(da->count, 0);
    ASSERT_EQ(da->capacity, 4);
    dynarray_destroy(da);
}

TEST(test_push_and_get) {
    DynArray *da = dynarray_create(4);
    ASSERT_EQ(dynarray_push(da, 10), 0);
    ASSERT_EQ(dynarray_push(da, 20), 0);
    ASSERT_EQ(dynarray_push(da, 30), 0);
    ASSERT_EQ(da->count, 3);
    ASSERT_EQ(dynarray_get(da, 0), 10);
    ASSERT_EQ(dynarray_get(da, 1), 20);
    ASSERT_EQ(dynarray_get(da, 2), 30);
    dynarray_destroy(da);
}

TEST(test_grow_beyond_capacity) {
    DynArray *da = dynarray_create(2);
    ASSERT_EQ(da->capacity, 2);
    ASSERT_EQ(dynarray_push(da, 100), 0);
    ASSERT_EQ(dynarray_push(da, 200), 0);
    /* This push makes the array grow. It must return 0 too. */
    ASSERT_EQ(dynarray_push(da, 300), 0);
    ASSERT_EQ(da->count, 3);
    ASSERT(da->capacity >= 3);
    ASSERT_EQ(dynarray_get(da, 0), 100);
    ASSERT_EQ(dynarray_get(da, 1), 200);
    ASSERT_EQ(dynarray_get(da, 2), 300);
    dynarray_destroy(da);
}

TEST(test_get_out_of_bounds) {
    DynArray *da = dynarray_create(2);
    ASSERT_EQ(dynarray_push(da, 42), 0);
    ASSERT_EQ(dynarray_get(da, 0), 42);
    ASSERT_EQ(dynarray_get(da, 1), -1);
    ASSERT_EQ(dynarray_get(da, -1), -1);
    dynarray_destroy(da);
}

TEST(test_push_failure_leaves_array_untouched) {
    DynArray *da = dynarray_create(2);
    ASSERT_EQ(dynarray_push(da, 1), 0);
    ASSERT_EQ(dynarray_push(da, 2), 0);
    int *items_before = da->items;
    cmetal_fail_next_alloc();  /* the next allocation fails */
    ASSERT_EQ(dynarray_push(da, 3), -1);
    ASSERT_EQ(da->count, 2);
    ASSERT_EQ(da->capacity, 2);
    ASSERT(da->items == items_before);
    ASSERT_EQ(dynarray_get(da, 0), 1);
    ASSERT_EQ(dynarray_get(da, 1), 2);
    /* The array must still work after the failed push. */
    ASSERT_EQ(dynarray_push(da, 3), 0);
    ASSERT_EQ(dynarray_get(da, 2), 3);
    dynarray_destroy(da);
}

TEST(test_create_needs_a_capacity) {
    ASSERT(dynarray_create(0) == NULL);
    ASSERT(dynarray_create(-1) == NULL);
}

int main(void) {
    RUN_TEST(test_create);
    RUN_TEST(test_create_needs_a_capacity);
    RUN_TEST(test_push_and_get);
    RUN_TEST(test_grow_beyond_capacity);
    RUN_TEST(test_get_out_of_bounds);
    RUN_TEST(test_push_failure_leaves_array_untouched);
    TEST_REPORT();
}
