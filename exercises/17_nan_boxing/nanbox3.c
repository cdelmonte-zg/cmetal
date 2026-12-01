// nanbox3.c - Pointers in a NaN-boxed value
//
// A Value is a 64-bit word that holds either a double or a
// boxed value. A boxed value has all the bits of BOX_MASK
// set: with those bits a double is a NaN, and its other bits
// can hold data. A boxed pointer also has the sign bit set,
// and its low 48 bits hold the address.
//
// Handle tables, lock-free algorithms and file formats store
// pointers or offsets in the spare bits of a word in the
// same way.
//
// The contract:
// - box_ptr and as_ptr return the same pointer for every
//   pointer whose address fits in the low 48 bits. On the
//   common 64-bit systems of today, the addresses of a
//   program fit in 48 bits. Larger addresses are outside the
//   contract.
// - is_ptr is true for a boxed pointer and for no other
//   value.
// - No double is a pointer. This includes the NaN that an
//   invalid operation produces, with either sign bit.
//
// main may crash. Three tests fail.
//
// TODO: fix box_ptr and as_ptr.

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

_Static_assert(sizeof(double) == 8,
               "this exercise assumes 64-bit doubles");
_Static_assert(sizeof(void *) == 8,
               "this exercise assumes a 64-bit target");
_Static_assert(UINTPTR_MAX == UINT64_MAX,
               "this exercise assumes 64-bit uintptr_t");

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
#define SIGN_BIT ((uint64_t)1 << 63)

// A boxed pointer has the sign bit and the bits of BOX_MASK
// set. The low 48 bits hold the address.
#define PTR_TAG (SIGN_BIT | BOX_MASK)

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

// is_ptr returns true if v is a boxed pointer.
bool is_ptr(Value v) {
    return (v & PTR_TAG) == PTR_TAG;
}

// box_ptr returns the Value that holds the pointer p.
Value box_ptr(void *p) {
    return PTR_TAG | ((uint64_t)(uintptr_t)p & 0xffffffff);
}

// as_ptr returns the pointer that v holds.
void *as_ptr(Value v) {
    return (void *)(uintptr_t)v;
}

int main(void) {
    int *n = malloc(sizeof(int));
    if (!n) {
        return 1;
    }
    *n = 41;

    Value v = box_ptr(n);
    printf("is_ptr: %d\n", is_ptr(v));

    // main reads the pointer back and writes through it.
    int *back = as_ptr(v);
    *back += 1;
    printf("round trip: *back = %d (expected 42)\n", *back);

    free(n);
    return 0;
}
