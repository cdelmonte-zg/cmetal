// ub_lab1.c - Undefined behavior lab 1
//
// set_bit sets one bit of an unsigned int. check_bit tests
// one bit. clear_bit clears one bit. The bit number n goes
// from 0 to 31.
//
// main and the tests may appear to work. The sanitizer step
// fails.
//
// TODO: fix the three functions for every n from 0 to 31.

#include <stdio.h>
#include <limits.h>

/* The bit numbers go up to 31, so unsigned int needs at
 * least 32 bits. C11 guarantees only 16. */
_Static_assert(UINT_MAX >= 0xFFFFFFFFu,
               "ub_lab1 needs a 32-bit unsigned int");

// set_bit sets bit n of *flags. Bit 0 is the least
// significant bit.
void set_bit(unsigned int *flags, int n) {
    *flags |= (1 << n);
}

// check_bit returns a nonzero value if bit n of flags is set.
int check_bit(unsigned int flags, int n) {
    return (flags & (1 << n)) != 0;
}

// clear_bit clears bit n of *flags.
void clear_bit(unsigned int *flags, int n) {
    *flags &= ~(1 << n);
}

int main(void) {
    unsigned int flags = 0;

    set_bit(&flags, 0);
    set_bit(&flags, 15);
    set_bit(&flags, 31);

    printf("Bit  0: %s\n",
           check_bit(flags, 0) ? "set" : "clear");
    printf("Bit 15: %s\n",
           check_bit(flags, 15) ? "set" : "clear");
    printf("Bit 31: %s\n",
           check_bit(flags, 31) ? "set" : "clear");
    printf("Bit  7: %s\n",
           check_bit(flags, 7) ? "set" : "clear");

    clear_bit(&flags, 15);
    printf("Bit 15 after clear: %s\n",
           check_bit(flags, 15) ? "set" : "clear");

    clear_bit(&flags, 31);
    printf("Bit 31 after clear: %s\n",
           check_bit(flags, 31) ? "set" : "clear");

    return 0;
}
