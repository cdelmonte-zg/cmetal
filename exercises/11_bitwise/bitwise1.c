// bitwise1.c - Bit counting and powers of two
//
// count_set_bits returns the number of bits of n that are
// 1. is_power_of_two returns 1 if n is a power of two, and
// 0 if it is not. 0 is not a power of two.
//
// Three tests fail.
//
// TODO: fix count_set_bits and is_power_of_two.

#include <stdio.h>
#include <limits.h>

// The tests assume that unsigned int has 32 bits. This is
// true on the platforms that cmetal supports, but C11
// guarantees only 16 bits. The assert checks the assumption.
// A correct count_set_bits works for any width.
_Static_assert(UINT_MAX == 0xFFFFFFFFu,
               "bitwise1's tests assume 32-bit unsigned int");

// count_set_bits returns the number of bits of n that are 1.
int count_set_bits(unsigned int n) {
    int count = 0;
    for (int i = 0; i < 16; i++) {
        if (n & (1u << i)) {
            count++;
        }
        n <<= 1;
    }
    return count;
}

// is_power_of_two returns 1 if n is a power of two, and 0 if
// it is not.
int is_power_of_two(unsigned int n) {
    return (n & (n - 1)) == 0;
}

int main(void) {
    printf("count_set_bits(0xFF) = %d\n", count_set_bits(0xFF));
    printf("count_set_bits(0xFFFFFFFF) = %d\n",
           count_set_bits(0xFFFFFFFF));
    printf("is_power_of_two(64) = %d\n", is_power_of_two(64));
    printf("is_power_of_two(0) = %d\n", is_power_of_two(0));
    return 0;
}
