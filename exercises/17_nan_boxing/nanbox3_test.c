// nanbox3_test.c - Tests for nanbox3.c

#include "cmetal_exercise.h"

TEST(test_pointer_round_trip) {
    int x = 7;
    Value v = box_ptr(&x);
    ASSERT(is_ptr(v));
    ASSERT(!is_double(v));
    ASSERT(as_ptr(v) == (void *)&x);
}

TEST(test_heap_pointer_survives_boxing) {
    int *n = malloc(sizeof(int));
    ASSERT(n != NULL);
    *n = 41;
    Value v = box_ptr(n);
    int *back = as_ptr(v);
    ASSERT(back == n);
    *back += 1;
    ASSERT_EQ(*n, 42);
    free(n);
}

TEST(test_full_48_bit_addresses_survive) {
    /* This address uses bits above bit 31. The contract
     * covers every address that fits in 48 bits. */
    void *high = (void *)(uintptr_t)0x00007f12345678f0;
    Value v = box_ptr(high);
    ASSERT(is_ptr(v));
    ASSERT(as_ptr(v) == high);
    /* This address has bit 47 set. */
    void *top = (void *)(uintptr_t)0x0000a12345678f00;
    v = box_ptr(top);
    ASSERT(is_ptr(v));
    ASSERT(as_ptr(v) == top);
}

TEST(test_representable_doubles_are_never_pointers) {
    ASSERT(!is_ptr(box_double(3.25)));
    ASSERT(!is_ptr(box_double(-3.25)));
    /* The quiet NaN, with each sign bit, is a double and not
     * a pointer. */
    uint64_t qnan = (uint64_t)0x7ff8000000000000;
    double pos_nan = bits_to_double(qnan);
    double neg_nan = bits_to_double(SIGN_BIT | qnan);
    ASSERT(!is_ptr(box_double(pos_nan)));
    ASSERT(!is_ptr(box_double(neg_nan)));
    volatile double zero = 0.0;
    double n = zero / zero;
    ASSERT(is_double(box_double(n)));
    ASSERT(!is_ptr(box_double(n)));
}

int main(void) {
    RUN_TEST(test_pointer_round_trip);
    RUN_TEST(test_heap_pointer_survives_boxing);
    RUN_TEST(test_full_48_bit_addresses_survive);
    RUN_TEST(test_representable_doubles_are_never_pointers);
    TEST_REPORT();
}
