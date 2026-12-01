// ub_lab2.c - Undefined behavior lab 2
//
// float_to_bits returns the IEEE 754 bits of a float.
// bits_to_float returns the float that has the given bits.
//
// cmetal compiles this file with gcc and the flags
// -O2 -Wstrict-aliasing=2.
//
// The file does not compile with these flags.
//
// TODO: fix float_to_bits and bits_to_float.

#include <stdio.h>
#include <stdint.h>
#include <string.h>

// float_to_bits returns the IEEE 754 bits of f.
uint32_t float_to_bits(float f) {
    uint32_t *p = (uint32_t *)&f;
    return *p;
}

// bits_to_float returns the float that has the given
// IEEE 754 bits.
float bits_to_float(uint32_t bits) {
    float *p = (float *)&bits;
    return *p;
}

// float_is_negative returns a nonzero value if the sign bit
// of f is set.
int float_is_negative(float f) {
    uint32_t bits = float_to_bits(f);
    return (bits >> 31) & 1;
}

int main(void) {
    float val = -3.14f;
    uint32_t bits = float_to_bits(val);

    printf("Float: %f\n", (double)val);
    printf("Bits:  0x%08X\n", bits);
    printf("Sign:  %s\n",
           float_is_negative(val) ? "negative" : "positive");

    float reconstructed = bits_to_float(bits);
    printf("Reconstructed: %f\n", (double)reconstructed);

    return 0;
}
