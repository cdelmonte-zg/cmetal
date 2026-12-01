// gc3_test.c - Tests for gc3.c

#include "cmetal_exercise.h"

TEST(test_set_name_owns_a_copy) {
    Heap h;
    heap_init(&h);
    Obj *o = heap_new(&h);
    ASSERT(o != NULL);
    char buf[16];
    snprintf(buf, sizeof(buf), "worker");
    ASSERT_EQ(obj_set_name(o, buf), 0);
    snprintf(buf, sizeof(buf), "gone");
    ASSERT_STR_EQ(o->name, "worker");
    heap_destroy(&h);
}

TEST(test_share_gives_separate_buffers) {
    /* After obj_share_name, the two objects hold equal
     * strings in two separate buffers. */
    Heap h;
    heap_init(&h);
    Obj *a = heap_new(&h);
    Obj *b = heap_new(&h);
    ASSERT(a != NULL);
    ASSERT(b != NULL);
    ASSERT_EQ(obj_set_name(a, "shared"), 0);
    ASSERT_EQ(obj_share_name(b, a), 0);
    ASSERT_STR_EQ(b->name, "shared");
    ASSERT(a->name != b->name);
    /* An object can share its name with itself. */
    ASSERT_EQ(obj_share_name(a, a), 0);
    ASSERT_STR_EQ(a->name, "shared");
    heap_destroy(&h);
}

TEST(test_share_failure_leaves_destination_unchanged) {
    /* When the allocation fails, obj_share_name must return
     * -1 and must not change dst. */
    Heap h;
    heap_init(&h);
    Obj *src = heap_new(&h);
    Obj *dst = heap_new(&h);
    ASSERT(src != NULL);
    ASSERT(dst != NULL);
    ASSERT_EQ(obj_set_name(src, "source"), 0);
    ASSERT_EQ(obj_set_name(dst, "keep"), 0);
    cmetal_fail_next_alloc();
    ASSERT_EQ(obj_share_name(dst, src), -1);
    ASSERT(dst->name != NULL); /* dst still has its name */
    ASSERT_STR_EQ(dst->name, "keep");
    ASSERT_STR_EQ(src->name, "source");
    heap_destroy(&h);
}

TEST(test_collected_objects_release_their_names) {
    Heap h;
    heap_init(&h);
    Obj *o = heap_new(&h);
    ASSERT(o != NULL);
    ASSERT_EQ(obj_set_name(o, "doomed"), 0);
    gc_collect(&h); /* o has no root */
    ASSERT_EQ(h.live, 0u);
    heap_destroy(&h);
}

TEST(test_set_name_failure_leaves_object_unchanged) {
    Heap h;
    heap_init(&h);
    Obj *o = heap_new(&h);
    ASSERT(o != NULL);
    ASSERT_EQ(obj_set_name(o, "keep"), 0);
    cmetal_fail_next_alloc();
    ASSERT_EQ(obj_set_name(o, "never"), -1);
    ASSERT_STR_EQ(o->name, "keep");
    cmetal_fail_next_alloc();
    Obj *b = heap_new(&h);
    ASSERT(b == NULL);
    heap_destroy(&h);
}

int main(void) {
    RUN_TEST(test_set_name_owns_a_copy);
    RUN_TEST(test_share_gives_separate_buffers);
    RUN_TEST(test_share_failure_leaves_destination_unchanged);
    RUN_TEST(test_collected_objects_release_their_names);
    RUN_TEST(test_set_name_failure_leaves_object_unchanged);
    TEST_REPORT();
}
