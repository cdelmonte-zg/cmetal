// ub_lab3_test.c - Tests for ub_lab3.c

#include "cmetal_exercise.h"

TEST(test_basic_push) {
    IntVec *v = intvec_new(4);
    intvec_push(v, 10);
    intvec_push(v, 20);
    ASSERT_EQ(v->count, 2);
    ASSERT_EQ(v->data[0], 10);
    ASSERT_EQ(v->data[1], 20);
    intvec_free(v);
}

TEST(test_push_beyond_capacity) {
    IntVec *v = intvec_new(2);
    intvec_push(v, 1);
    intvec_push(v, 2);
    intvec_push(v, 3);  /* this push needs a reallocation */
    ASSERT_EQ(v->count, 3);
    ASSERT_EQ(v->data[0], 1);
    ASSERT_EQ(v->data[1], 2);
    ASSERT_EQ(v->data[2], 3);
    intvec_free(v);
}

TEST(test_sum_without_growth) {
    /* The capacity is 8 and the count is 2. Two pushes fit
     * without a reallocation. */
    IntVec *v = intvec_new(8);
    intvec_push(v, 100);
    intvec_push(v, 200);
    /* sum = data[0] + 10 + 20 = 100 + 30 = 130 */
    int result = sum_after_push(v, 0, 2);
    ASSERT_EQ(result, 130);
    intvec_free(v);
}

TEST(test_sum_with_growth) {
    /* The capacity is 2 and the count is 2. Four pushes need
     * a reallocation. */
    IntVec *v = intvec_new(2);
    intvec_push(v, 100);
    intvec_push(v, 200);
    /* sum = data[0] + 10 + 20 + 30 + 40 = 100 + 100 = 200 */
    int result = sum_after_push(v, 0, 4);
    ASSERT_EQ(result, 200);
    intvec_free(v);
}

TEST(test_sum_second_element) {
    IntVec *v = intvec_new(2);
    intvec_push(v, 100);
    intvec_push(v, 200);
    /* sum = data[1] + 10 + 20 + 30 + 40 = 200 + 100 = 300 */
    int result = sum_after_push(v, 1, 4);
    ASSERT_EQ(result, 300);
    intvec_free(v);
}

int main(void) {
    RUN_TEST(test_basic_push);
    RUN_TEST(test_push_beyond_capacity);
    RUN_TEST(test_sum_without_growth);
    RUN_TEST(test_sum_with_growth);
    RUN_TEST(test_sum_second_element);
    TEST_REPORT();
}
