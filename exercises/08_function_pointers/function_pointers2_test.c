// function_pointers2_test.c - Tests for function_pointers2.c

#include "cmetal_exercise.h"

TEST(test_sort_ascending) {
    int a[] = {5, 3, 8, 1, 9, 2};
    ASSERT_EQ(bubble_sort(a, 6, sizeof(int), cmp_int_asc), 0);
    ASSERT_EQ(a[0], 1); ASSERT_EQ(a[1], 2); ASSERT_EQ(a[2], 3);
    ASSERT_EQ(a[3], 5); ASSERT_EQ(a[4], 8); ASSERT_EQ(a[5], 9);
}

TEST(test_sort_descending) {
    int a[] = {5, 3, 8, 1, 9, 2};
    ASSERT_EQ(bubble_sort(a, 6, sizeof(int), cmp_int_desc), 0);
    ASSERT_EQ(a[0], 9); ASSERT_EQ(a[1], 8); ASSERT_EQ(a[2], 5);
    ASSERT_EQ(a[3], 3); ASSERT_EQ(a[4], 2); ASSERT_EQ(a[5], 1);
}

TEST(test_already_sorted) {
    int a[] = {1, 2, 3, 4, 5};
    ASSERT_EQ(bubble_sort(a, 5, sizeof(int), cmp_int_asc), 0);
    ASSERT_EQ(a[0], 1); ASSERT_EQ(a[1], 2); ASSERT_EQ(a[2], 3);
    ASSERT_EQ(a[3], 4); ASSERT_EQ(a[4], 5);
}

TEST(test_single_element) {
    int a[] = {42};
    ASSERT_EQ(bubble_sort(a, 1, sizeof(int), cmp_int_asc), 0);
    ASSERT_EQ(a[0], 42);
}

TEST(test_sort_large_elements) {
    /* Each element has 84 bytes. The sort must work for any
     * element size. */
    big_record_t recs[4] = {
        {"delta", 4},
        {"beta", 2},
        {"alpha", 1},
        {"gamma", 3},
    };
    int rc = bubble_sort(recs, 4, sizeof(big_record_t),
                         cmp_big_record_key);
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(recs[0].key, 1);
    ASSERT_STR_EQ(recs[0].label, "alpha");
    ASSERT_EQ(recs[1].key, 2);
    ASSERT_STR_EQ(recs[1].label, "beta");
    ASSERT_EQ(recs[3].key, 4);
    ASSERT_STR_EQ(recs[3].label, "delta");
}

TEST(test_sort_reports_allocation_failure) {
    int a[] = {3, 1, 2};
    cmetal_fail_next_alloc();  /* the next allocation fails */
    ASSERT_EQ(bubble_sort(a, 3, sizeof(int), cmp_int_asc), -1);
    /* The array is unchanged after the failure. */
    ASSERT_EQ(a[0], 3);
    ASSERT_EQ(a[1], 1);
    ASSERT_EQ(a[2], 2);
    /* A later sort succeeds. */
    ASSERT_EQ(bubble_sort(a, 3, sizeof(int), cmp_int_asc), 0);
    ASSERT_EQ(a[0], 1);
    ASSERT_EQ(a[1], 2);
    ASSERT_EQ(a[2], 3);
}

int main(void) {
    RUN_TEST(test_sort_ascending);
    RUN_TEST(test_sort_descending);
    RUN_TEST(test_already_sorted);
    RUN_TEST(test_single_element);
    RUN_TEST(test_sort_large_elements);
    RUN_TEST(test_sort_reports_allocation_failure);
    TEST_REPORT();
}
