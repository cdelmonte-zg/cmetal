// structs1_test.c - Tests for structs1.c

#include "cmetal_exercise.h"

TEST(test_point_size) {
    /* Two ints take 8 bytes: no padding. */
    ASSERT_EQ(sizeof(point_t), 2 * sizeof(int));
}

TEST(test_record_size) {
    /* 16 bytes is the smallest size that the three fields and
     * the alignment of double allow. The asserts in
     * structs1.c check the sizes that this number assumes. */
    ASSERT_EQ(record_size(), 16u);
}

TEST(test_record_field_values) {
    record_t r = make_record(2.718, 100, 'Z');
    ASSERT(r.value > 2.71 && r.value < 2.72);
    ASSERT_EQ(r.count, 100);
    ASSERT_EQ(r.flag, 'Z');
}

TEST(test_point_fields) {
    point_t p;
    p.x = -5;
    p.y = 10;
    ASSERT_EQ(p.x, -5);
    ASSERT_EQ(p.y, 10);
}

TEST(test_record_keeps_its_fields) {
    /* The fields keep their types, and record_t keeps the
     * alignment of a double. */
    record_t r = make_record(1.0, 1, 'a');
    ASSERT_EQ(sizeof(r.value), sizeof(double));
    ASSERT_EQ(sizeof(r.count), sizeof(int));
    ASSERT_EQ(sizeof(r.flag), sizeof(char));
    ASSERT_EQ(_Alignof(record_t), _Alignof(double));
}

int main(void) {
    RUN_TEST(test_point_size);
    RUN_TEST(test_record_size);
    RUN_TEST(test_record_keeps_its_fields);
    RUN_TEST(test_record_field_values);
    RUN_TEST(test_point_fields);
    TEST_REPORT();
}
