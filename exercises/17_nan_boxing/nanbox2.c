// nanbox2.c - Integers in a NaN-boxed value
//
// A Value is a 64-bit word that holds either a double or a
// boxed value. A boxed value has all the bits of BOX_MASK
// set: with those bits a double is a NaN, and its other bits
// can hold data. In a boxed value, bits 48 and 49 hold a
// tag, and bits 0 to 31 hold a 32-bit integer.
//
// Hash keys, duplicate detection and cache lookups depend on
// the same two operations: storing a signed integer in a
// wider word, and comparing values that can hold a double.
//
// The contract:
// - box_int and as_int return the same int32_t for every
//   int32_t, and is_int is true for the boxed value.
// - A boxed integer is never a double.
// - value_equal compares two doubles as numbers: 0.0 equals
//   -0.0, and a NaN does not equal itself. It compares every
//   other pair of values bit by bit.
//
// Three tests fail.
//
// TODO: fix box_int and value_equal.

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

_Static_assert(sizeof(double) == 8,
               "this exercise assumes 64-bit doubles");

typedef uint64_t Value;

// double_to_bits returns the bits of d. A memcpy between two
// objects of the same size is defined. A cast from double *
// to uint64_t * would break the strict aliasing rule.
static inline uint64_t double_to_bits(double d) {
    uint64_t b;
    memcpy(&b, &d, sizeof b);
    return b;
}

// bits_to_double returns the double that has the bits b.
static inline double bits_to_double(uint64_t b) {
    double d;
    memcpy(&d, &b, sizeof d);
    return d;
}

// BOX_MASK marks the boxed values: all the exponent bits and
// the mantissa bits 51 and 50 are 1.
#define BOX_MASK ((uint64_t)0x7ffc000000000000)

// Bits 48 and 49 hold the tag. Bits 0 to 31 hold the integer.
#define TAG_MASK ((uint64_t)3 << 48)
#define TAG_INT  ((uint64_t)1 << 48)

// is_double returns true if v is a double, and false if v is
// a boxed value.
bool is_double(Value v) {
    return (v & BOX_MASK) != BOX_MASK;
}

// box_double returns the Value that holds d.
Value box_double(double d) {
    return double_to_bits(d);
}

// as_double returns the double that v holds.
double as_double(Value v) {
    return bits_to_double(v);
}

// is_int returns true if v is a boxed integer.
bool is_int(Value v) {
    return (v & (BOX_MASK | TAG_MASK)) == (BOX_MASK | TAG_INT);
}

// box_int returns the Value that holds the integer i.
Value box_int(int32_t i) {
    return BOX_MASK | TAG_INT | (uint64_t)i;
}

// as_int returns the integer that v holds.
int32_t as_int(Value v) {
    return (int32_t)(uint32_t)(v & 0xffffffff);
}

// The contract of value_equal is at the top of the file.
bool value_equal(Value a, Value b) {
    return a == b;
}

int main(void) {
    Value pos = box_int(42);
    Value neg = box_int(-5);
    printf("box_int(42):  is_int=%d  as_int=%d\n", is_int(pos),
           as_int(pos));
    printf("box_int(-5):  is_int=%d  as_int=%d\n",
           is_int(neg), as_int(neg));

    printf("0.0 equals -0.0:   %d (expected 1)\n",
           value_equal(box_double(0.0), box_double(-0.0)));
    volatile double zero = 0.0;
    double n = zero / zero;
    printf("NaN equals itself: %d (expected 0)\n",
           value_equal(box_double(n), box_double(n)));
    return 0;
}
