// nanbox1_test.c - Tests for nanbox1.c

#include "cmetal_exercise.h"

TEST(test_doubles_round_trip) {
    double samples[] = { 0.0, -0.0, 1.0, -3.25, 1e300, 5e-324 };
    size_t count = sizeof(samples) / sizeof(samples[0]);
    for (size_t i = 0; i < count; i++) {
        Value v = box_double(samples[i]);
        ASSERT(is_double(v));
        ASSERT(as_double(v) == samples[i]);
    }
}

TEST(test_canonical_nan_is_still_a_double) {
    /* 0.0 / 0.0 produces the quiet NaN. Some CPUs also set
     * its sign bit. The contract covers this NaN. */
    volatile double zero = 0.0;
    double n = zero / zero;
    Value v = box_double(n);
    ASSERT(is_double(v));
    double back = as_double(v);
    ASSERT(back != back); /* back is still a NaN */
    /* The same NaN, written as bits, with each sign bit. */
    double pos_nan = bits_to_double(QNAN);
    double neg_nan = bits_to_double((uint64_t)1 << 63 | QNAN);
    ASSERT(is_double(box_double(pos_nan)));
    ASSERT(is_double(box_double(neg_nan)));
}

TEST(test_singletons_are_distinct_non_doubles) {
    Value nil = nil_val();
    Value f = box_bool(false);
    Value t = box_bool(true);
    ASSERT(!is_double(nil));
    ASSERT(!is_double(f));
    ASSERT(!is_double(t));
    ASSERT(is_nil(nil));
    ASSERT(is_bool(f));
    ASSERT(is_bool(t));
    ASSERT(!as_bool(f));
    ASSERT(as_bool(t));
    /* The three values are different. */
    ASSERT(nil != f);
    ASSERT(nil != t);
    ASSERT(f != t);
    /* The Value true is not nil. */
    ASSERT(!is_nil(t));
}

int main(void) {
    RUN_TEST(test_doubles_round_trip);
    RUN_TEST(test_canonical_nan_is_still_a_double);
    RUN_TEST(test_singletons_are_distinct_non_doubles);
    TEST_REPORT();
}
