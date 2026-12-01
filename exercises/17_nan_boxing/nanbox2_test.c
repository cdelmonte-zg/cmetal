// nanbox2_test.c - Tests for nanbox2.c

#include "cmetal_exercise.h"

TEST(test_ints_round_trip) {
    int32_t samples[] = {0,  1,         42,       -1,
                         -5, INT32_MAX, INT32_MIN};
    size_t count = sizeof(samples) / sizeof(samples[0]);
    for (size_t i = 0; i < count; i++) {
        Value v = box_int(samples[i]);
        ASSERT(is_int(v));
        ASSERT(!is_double(v));
        ASSERT_EQ(as_int(v), samples[i]);
    }
}

TEST(test_negative_ints_keep_their_tag) {
    /* The boxed value of a negative integer must have the
     * tag TAG_INT. */
    Value v = box_int(-5);
    ASSERT(is_int(v));
    ASSERT((v & TAG_MASK) == TAG_INT);
}

TEST(test_doubles_compare_by_value) {
    ASSERT(value_equal(box_double(0.0), box_double(-0.0)));
    ASSERT(value_equal(box_double(1.5), box_double(1.5)));
    ASSERT(!value_equal(box_double(1.5), box_double(2.5)));
    /* A NaN does not equal itself, even with the same bits. */
    volatile double zero = 0.0;
    double n = zero / zero;
    ASSERT(!value_equal(box_double(n), box_double(n)));
}

TEST(test_non_doubles_compare_by_identity) {
    ASSERT(value_equal(box_int(7), box_int(7)));
    ASSERT(!value_equal(box_int(7), box_int(8)));
    /* An integer never equals a double, even with the same
     * numeric value. The two values have different types. */
    ASSERT(!value_equal(box_int(0), box_double(0.0)));
    /* Two boxed values with another tag are equal when their
     * bits are equal. */
    Value other = BOX_MASK | ((uint64_t)2 << 48) | 5;
    Value same = BOX_MASK | ((uint64_t)2 << 48) | 5;
    Value different = BOX_MASK | ((uint64_t)2 << 48) | 6;
    ASSERT(value_equal(other, same));
    ASSERT(!value_equal(other, different));
    ASSERT(!value_equal(other, box_int(5)));
}

int main(void) {
    RUN_TEST(test_ints_round_trip);
    RUN_TEST(test_negative_ints_keep_their_tag);
    RUN_TEST(test_doubles_compare_by_value);
    RUN_TEST(test_non_doubles_compare_by_identity);
    TEST_REPORT();
}
