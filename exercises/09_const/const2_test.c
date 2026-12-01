// const2_test.c - Tests for const2.c

#include "cmetal_exercise.h"

/* The pointer that find_first returns does not allow a
 * write to the array. */
_Static_assert(_Generic(find_first((const int *)0, 0, 0),
                        const int *: 1, default: 0),
               "find_first returns the wrong type");

TEST(test_find_first_found) {
    const int arr[] = {10, 20, 30, 40, 50};
    const int *p = find_first(arr, 5, 30);
    ASSERT(p != NULL);
    ASSERT_EQ(*p, 30);
    ASSERT_EQ(p - arr, 2);
}

TEST(test_find_first_not_found) {
    const int arr[] = {1, 2, 3};
    const int *p = find_first(arr, 3, 99);
    ASSERT(p == NULL);
}

TEST(test_find_first_returns_first) {
    const int arr[] = {5, 5, 5};
    const int *p = find_first(arr, 3, 5);
    ASSERT(p != NULL);
    ASSERT_EQ(p - arr, 0);
}

TEST(test_array_fill_basic) {
    int arr[5] = {0};
    array_fill(arr, 5, 42);
    for (int i = 0; i < 5; i++) {
        ASSERT_EQ(arr[i], 42);
    }
}

TEST(test_array_fill_zero) {
    int arr[3] = {1, 2, 3};
    array_fill(arr, 3, 0);
    for (int i = 0; i < 3; i++) {
        ASSERT_EQ(arr[i], 0);
    }
}

TEST(test_array_fill_single) {
    int arr[1] = {99};
    array_fill(arr, 1, -1);
    ASSERT_EQ(arr[0], -1);
}

int main(void) {
    RUN_TEST(test_find_first_found);
    RUN_TEST(test_find_first_not_found);
    RUN_TEST(test_find_first_returns_first);
    RUN_TEST(test_array_fill_basic);
    RUN_TEST(test_array_fill_zero);
    RUN_TEST(test_array_fill_single);
    TEST_REPORT();
}
