// ub_lab4.c - Undefined behavior lab 4
//
// factorial stores n! in *result and returns 0. It returns
// -1 when n is negative or when n! does not fit in an int.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix factorial.

#include <stdio.h>
#include <limits.h>

/* The tests assume a 32-bit int: 12! fits and 13! does not. */
_Static_assert(INT_MAX == 2147483647,
               "ub_lab4 assumes a 32-bit int");

// factorial stores n! in *result and returns 0. It returns
// -1 if n < 0 or if n! does not fit in an int.
int factorial(int n, int *result) {
    if (n < 0) {
        return -1;
    }

    int fact = 1;
    for (int i = 2; i <= n; i++) {
        fact *= i;
    }

    *result = fact;
    return 0;
}

int main(void) {
    for (int i = 0; i <= 15; i++) {
        int result;
        if (factorial(i, &result) == 0) {
            printf("%2d! = %d\n", i, result);
        } else {
            printf("%2d! = OVERFLOW\n", i);
        }
    }
    return 0;
}
