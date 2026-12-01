// gc2_test.c - Tests for gc2.c

#include "cmetal_exercise.h"

TEST(test_collect_frees_garbage) {
    Heap h;
    heap_init(&h);
    Obj *root = heap_new(&h, 1);
    heap_add_root(&h, root);
    heap_new(&h, 2);
    gc_collect(&h);
    ASSERT_EQ(h.live, 1u);
    heap_destroy(&h);
}

TEST(test_repeated_collections_are_safe) {
    /* The second and the third collection walk the list that
     * the first one changed. */
    Heap h;
    heap_init(&h);
    Obj *root = heap_new(&h, 1);
    heap_add_root(&h, root);
    heap_new(&h, 2);
    heap_new(&h, 3);
    gc_collect(&h);
    gc_collect(&h);
    gc_collect(&h);
    ASSERT_EQ(h.live, 1u);
    heap_destroy(&h);
}

TEST(test_object_is_freed_after_root_removal) {
    /* The object is reachable in the first collection. After
     * the test removes the root, the next collection must
     * free the object. */
    Heap h;
    heap_init(&h);
    Obj *a = heap_new(&h, 1);
    heap_add_root(&h, a);
    gc_collect(&h);
    ASSERT_EQ(h.live, 1u);
    heap_remove_root(&h, a);
    gc_collect(&h);
    ASSERT_EQ(h.live, 0u);
    heap_destroy(&h);
}

TEST(test_garbage_between_live_objects) {
    /* The list holds garbage before, between and after the
     * two reachable objects. */
    Heap h;
    heap_init(&h);
    heap_new(&h, 1);
    Obj *a = heap_new(&h, 2);
    heap_new(&h, 3);
    Obj *b = heap_new(&h, 4);
    heap_new(&h, 5);
    heap_add_root(&h, a);
    ASSERT_EQ(obj_add_ref(a, b), 0);
    gc_collect(&h);
    ASSERT_EQ(h.live, 2u);
    /* The list holds a and b, and nothing else. */
    int count = 0;
    for (Obj *o = h.all; o != NULL; o = o->next) {
        ASSERT(o == a || o == b);
        count++;
    }
    ASSERT_EQ(count, 2);
    gc_collect(&h);
    ASSERT_EQ(h.live, 2u);
    heap_destroy(&h);
}

TEST(test_destroy_after_collect) {
    Heap h;
    heap_init(&h);
    Obj *root = heap_new(&h, 1);
    heap_add_root(&h, root);
    heap_new(&h, 2);
    gc_collect(&h);
    /* heap_destroy walks the list that the sweep changed. */
    heap_destroy(&h);
    ASSERT_EQ(h.live, 0u);
}

int main(void) {
    RUN_TEST(test_collect_frees_garbage);
    RUN_TEST(test_repeated_collections_are_safe);
    RUN_TEST(test_object_is_freed_after_root_removal);
    RUN_TEST(test_garbage_between_live_objects);
    RUN_TEST(test_destroy_after_collect);
    TEST_REPORT();
}
