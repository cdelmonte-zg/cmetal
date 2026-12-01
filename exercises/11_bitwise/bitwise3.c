// bitwise3.c - Bit manipulation
//
// next_power_of_two returns the smallest power of two that
// is greater than or equal to n. highest_set_bit returns the
// position of the highest bit of n that is 1. swap_nibbles
// exchanges the two halves of a byte.
//
// swap_nibbles is correct.
//
// Five tests fail.
//
// TODO: fix next_power_of_two and highest_set_bit.

#include <stdio.h>
#include <limits.h>

// next_power_of_two and the tests assume that unsigned int
// has 32 bits. The assert checks the assumption.
_Static_assert(UINT_MAX == 0xFFFFFFFFu,
               "bitwise3 assumes 32-bit unsigned int");

// next_power_of_two returns the smallest power of two that
// is greater than or equal to n. It sets every bit below the
// highest bit of n that is 1, and then it adds 1. n must not
// be larger than 2^31: the next power of two does not fit in
// 32 bits.
unsigned int next_power_of_two(unsigned int n) {
    if (n == 0) {
        return 1;
    }
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}

// highest_set_bit returns the position of the highest bit of
// n that is 1. Bit 0 is the least significant bit. The
// function returns -1 if n is 0.
int highest_set_bit(unsigned int n) {
    if (n == 0) {
        return -1;
    }
    int pos = 0;
    while (n >>= 1) {
        pos++;
    }
    return pos + 1;
}

// swap_nibbles exchanges bits 3 to 0 and bits 7 to 4 of
// byte. For example, 0xAB becomes 0xBA. The function uses
// only the low 8 bits of byte. The other bits of the result
// are 0.
unsigned int swap_nibbles(unsigned int byte) {
    unsigned int low = byte & 0x0F;
    unsigned int high = (byte >> 4) & 0x0F;
    return (low << 4) | high;
}

int main(void) {
    printf("next_power_of_two(5) = %u\n", next_power_of_two(5));
    printf("next_power_of_two(8) = %u\n", next_power_of_two(8));
    printf("next_power_of_two(1) = %u\n", next_power_of_two(1));
    printf("highest_set_bit(1) = %d\n", highest_set_bit(1));
    printf("highest_set_bit(128) = %d\n", highest_set_bit(128));
    printf("swap_nibbles(0xAB) = 0x%X\n", swap_nibbles(0xAB));
    return 0;
}
