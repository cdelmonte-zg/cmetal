// memory3_test.c - Tests for memory3.c

#include "cmetal_exercise.h"

TEST(test_create) {
    Matrix *m = matrix_create(3, 3);
    ASSERT(m != NULL);
    ASSERT(m->data != NULL);
    ASSERT_EQ(m->rows, 3);
    ASSERT_EQ(m->cols, 3);
    matrix_destroy(&m);
}

TEST(test_set_and_get) {
    Matrix *m = matrix_create(3, 3);
    matrix_set(m, 0, 0, 1);
    matrix_set(m, 1, 1, 5);
    matrix_set(m, 2, 2, 9);
    ASSERT_EQ(matrix_get(m, 0, 0), 1);
    ASSERT_EQ(matrix_get(m, 1, 1), 5);
    ASSERT_EQ(matrix_get(m, 2, 2), 9);
    /* The other cells are still 0. */
    ASSERT_EQ(matrix_get(m, 0, 1), 0);
    ASSERT_EQ(matrix_get(m, 1, 0), 0);
    matrix_destroy(&m);
}

TEST(test_bounds_check) {
    Matrix *m = matrix_create(3, 3);
    ASSERT_EQ(matrix_get(m, -1, 0), -1);
    ASSERT_EQ(matrix_get(m, 0, -1), -1);
    ASSERT_EQ(matrix_get(m, 3, 0), -1);
    ASSERT_EQ(matrix_get(m, 0, 3), -1);
    matrix_destroy(&m);
}

TEST(test_empty_matrix) {
    Matrix *m = matrix_create(0, 0);
    ASSERT(m != NULL);
    ASSERT_EQ(m->rows, 0);
    ASSERT_EQ(m->data, NULL);
    matrix_destroy(&m);
}

TEST(test_destroy_nulls_caller_pointer) {
    Matrix *m = matrix_create(2, 2);
    ASSERT(m != NULL);
    matrix_destroy(&m);
    ASSERT(m == NULL);
}

TEST(test_double_destroy_is_safe) {
    Matrix *m = matrix_create(2, 2);
    ASSERT(m != NULL);
    matrix_destroy(&m);
    matrix_destroy(&m);  /* m is NULL: this call does nothing */
    ASSERT(m == NULL);
    matrix_destroy(NULL);  /* this call does nothing too */
}

int main(void) {
    RUN_TEST(test_create);
    RUN_TEST(test_set_and_get);
    RUN_TEST(test_bounds_check);
    RUN_TEST(test_empty_matrix);
    RUN_TEST(test_destroy_nulls_caller_pointer);
    RUN_TEST(test_double_destroy_is_safe);
    TEST_REPORT();
}
