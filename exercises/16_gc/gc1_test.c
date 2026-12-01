// gc1_test.c - Tests for gc1.c

#include "cmetal_exercise.h"

TEST(test_unreachable_is_collected) {
    Heap h;
    heap_init(&h);
    Obj *root = heap_new(&h, 1);
    heap_add_root(&h, root);
    heap_new(&h, 2); /* no root and no reference */
    ASSERT_EQ(h.live, 2u);
    gc_collect(&h);
    ASSERT_EQ(h.live, 1u);
    heap_destroy(&h);
}

TEST(test_root_with_two_children) {
    /* The root refers to two objects. Both are reachable. */
    Heap h;
    heap_init(&h);
    Obj *root = heap_new(&h, 1);
    Obj *left = heap_new(&h, 2);
    Obj *right = heap_new(&h, 3);
    heap_add_root(&h, root);
    ASSERT_EQ(obj_add_ref(root, left), 0);
    ASSERT_EQ(obj_add_ref(root, right), 0);
    gc_collect(&h);
    ASSERT_EQ(h.live, 3u);
    heap_destroy(&h);
}

TEST(test_chain_of_three_objects) {
    Heap h;
    heap_init(&h);
    Obj *root = heap_new(&h, 1);
    Obj *mid = heap_new(&h, 2);
    Obj *leaf = heap_new(&h, 3);
    heap_add_root(&h, root);
    obj_add_ref(root, mid);
    obj_add_ref(mid, leaf);
    gc_collect(&h);
    ASSERT_EQ(h.live, 3u);
    heap_destroy(&h);
}

TEST(test_cycle_with_a_root) {
    /* Two objects refer to each other, and one of them is a
     * root. gc_collect must return, and both objects stay. */
    Heap h;
    heap_init(&h);
    Obj *a = heap_new(&h, 1);
    Obj *b = heap_new(&h, 2);
    heap_add_root(&h, a);
    obj_add_ref(a, b);
    obj_add_ref(b, a);
    gc_collect(&h);
    ASSERT_EQ(h.live, 2u);
    /* Without a root, the two objects are not reachable. */
    heap_remove_root(&h, a);
    gc_collect(&h);
    ASSERT_EQ(h.live, 0u);
    heap_destroy(&h);
}

TEST(test_allocation_failure_is_reported) {
    Heap h;
    heap_init(&h);
    cmetal_fail_next_alloc();
    ASSERT(heap_new(&h, 1) == NULL);
    ASSERT_EQ(h.live, 0u);
    heap_destroy(&h);
}

int main(void) {
    RUN_TEST(test_unreachable_is_collected);
    RUN_TEST(test_root_with_two_children);
    RUN_TEST(test_chain_of_three_objects);
    RUN_TEST(test_cycle_with_a_root);
    RUN_TEST(test_allocation_failure_is_reported);
    TEST_REPORT();
}
