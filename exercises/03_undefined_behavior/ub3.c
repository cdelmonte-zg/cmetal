// ub3.c - Arithmetic conversions
//
// square_u16 returns x * x for a uint16_t x. dot_u16 returns
// the sum of the products a[i] * b[i] of two uint16_t arrays.
// Both functions return a uint32_t.
//
// main and the tests may appear to work. The sanitizer step
// fails.
//
// TODO: fix square_u16 and dot_u16.

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

/* This exercise assumes a 32-bit int. */
_Static_assert(INT_MAX == 2147483647,
               "ub3 requires a 32-bit int");

// square_u16 returns x * x. The result always fits in a
// uint32_t.
uint32_t square_u16(uint16_t x) {
    return x * x;
}

// dot_u16 returns a[0]*b[0] + ... + a[n-1]*b[n-1]. The sum
// wraps modulo 2^32.
uint32_t dot_u16(const uint16_t *a, const uint16_t *b, int n) {
    uint32_t sum = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

int main(void) {
    printf("square_u16(300)   = %" PRIu32 "\n",
           square_u16(300));
    printf("square_u16(65535) = %" PRIu32 "\n",
           square_u16(65535));

    uint16_t a[3] = {1000, 2000, 65535};
    uint16_t b[3] = {1000, 2000, 65535};
    printf("dot_u16           = %" PRIu32 "\n",
           dot_u16(a, b, 3));

    return 0;
}
