// strings3.c - String to integer
//
// my_strtoi converts a string to an int. It accepts leading
// spaces, tabs and newlines, then an optional + or - sign,
// then decimal digits. It stops at the first character that
// is not a digit.
//
// my_strtoi returns one of these codes:
//    0  The function stored the value in *result.
//   -1  The string is NULL or has no digits.
//   -2  The value does not fit in an int.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix my_strtoi.

#include <stdio.h>
#include <limits.h>

/* The tests use the strings "2147483647" and "-2147483648"
 * as the limits of int. They assume a 32-bit two's
 * complement int. C11 does not guarantee it, so the assert
 * below checks it. */
_Static_assert(INT_MAX == 2147483647 &&
               INT_MIN == (-2147483647 - 1),
               "strings3 requires a 32-bit two's-complement "
               "int");

// The contract of my_strtoi is at the top of the file.
int my_strtoi(const char *s, int *result) {
    if (s == NULL) {
        return -1;
    }

    // Skip leading whitespace
    while (*s == ' ' || *s == '\t' || *s == '\n') {
        s++;
    }

    // Handle optional sign
    if (*s == '+' || *s == '-') {
        s++;
    }

    // Must have at least one digit
    if (*s < '0' || *s > '9') {
        return -1;
    }

    int value = 0;
    while (*s >= '0' && *s <= '9') {
        int digit = *s - '0';
        value = value * 10 + digit;
        s++;
    }

    *result = value;
    return 0;
}

int main(void) {
    int val;
    const char *tests[] = {"42", "-7", "  +123", "abc", "",
                           "2147483648", NULL};

    for (int i = 0; tests[i] != NULL; i++) {
        int rc = my_strtoi(tests[i], &val);
        if (rc == 0) {
            printf("\"%s\" -> %d\n", tests[i], val);
        } else {
            printf("\"%s\" -> error %d\n", tests[i], rc);
        }
    }

    return 0;
}
