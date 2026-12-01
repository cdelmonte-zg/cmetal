// nanbox1.c - NaN boxing
//
// An IEEE 754 double has 1 sign bit, 11 exponent bits and 52
// mantissa bits. When all the exponent bits are 1 and the
// mantissa is not 0, the double is a NaN. The mantissa bits
// of a NaN can hold other data. NaN boxing uses them: one
// 64-bit word holds either a double or a small tagged value.
//
// A Value is such a word. It holds a double, nil, false or
// true. A Value that has all the bits of BOX_MASK set is a
// boxed value. Every other Value is a double.
//
// Arrays of values, message slots and handle tables use this
// layout to stay compact.
//
// The contract:
// - box_double and as_double return the same double for
//   every double that is not a NaN, and is_double is true
//   for it.
// - The same holds for the NaN that an invalid operation
//   such as 0.0 / 0.0 produces, with either sign bit.
// - A NaN with other mantissa bits is outside the contract.
//   Arithmetic can copy the mantissa of a NaN operand into
//   its result, so a program must not rely on such a NaN.
// - nil, false and true are three different values, and none
//   of them is a double.
//
// Two tests fail.
//
// TODO: fix BOX_MASK and box_bool.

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

// QNAN is the quiet NaN: all the exponent bits and the top
// mantissa bit are 1.
#define QNAN ((uint64_t)0x7ff8000000000000)

// BOX_MASK marks the boxed values.
#define BOX_MASK QNAN

#define NIL_VAL   (BOX_MASK | 1)
#define FALSE_VAL (BOX_MASK | 2)
#define TRUE_VAL  (BOX_MASK | 3)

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

// nil_val returns the Value nil.
Value nil_val(void) {
    return NIL_VAL;
}

// is_nil returns true if v is nil.
bool is_nil(Value v) {
    return v == NIL_VAL;
}

// box_bool returns FALSE_VAL for false and TRUE_VAL for true.
Value box_bool(bool b) {
    return BOX_MASK | (uint64_t)b;
}

// is_bool returns true if v is the Value false or the Value
// true.
bool is_bool(Value v) {
    return v == FALSE_VAL || v == TRUE_VAL;
}

// as_bool returns true if v is the Value true.
bool as_bool(Value v) {
    return v == TRUE_VAL;
}

// classify returns the name of the type of v.
static const char *classify(Value v) {
    if (is_double(v)) {
        return "double";
    }
    if (is_nil(v)) {
        return "nil";
    }
    if (is_bool(v)) {
        return as_bool(v) ? "true" : "false";
    }
    return "unknown";
}

int main(void) {
    printf("3.25        -> %s\n", classify(box_double(3.25)));
    printf("nil         -> %s\n", classify(nil_val()));
    printf("true        -> %s\n", classify(box_bool(true)));
    printf("false       -> %s\n", classify(box_bool(false)));

    // 0.0 / 0.0 produces a NaN. That NaN must be a double.
    volatile double zero = 0.0;
    double n = zero / zero;
    printf("0.0/0.0     -> %s\n", classify(box_double(n)));
    return 0;
}
