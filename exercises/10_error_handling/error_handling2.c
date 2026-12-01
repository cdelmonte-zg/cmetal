// error_handling2.c - Input validation
//
// read_pair parses a string of the form "<int>,<int>", for
// example "42,-7". It stores the two numbers in *a and *b.
//
// read_pair returns one of these codes:
//    0  The function stored both numbers.
//   -1  The input is NULL or an empty string.
//   -2  The input has no comma.
//   -3  The first number is not valid.
//   -4  The second number is not valid.
//
// A number is valid when it has an optional '-', then one
// or more digits, and its value fits in an int. read_pair
// does not change *a or *b when it returns an error.
//
// The helpers is_valid_int and parse_int are correct.
//
// The tests may crash.
//
// TODO: fix read_pair.

#include <stdio.h>
#include <string.h>
#include <limits.h>

/* parse_int and the tests of the limits of int assume a
 * 32-bit two's complement int. The assert checks it. */
_Static_assert(INT_MAX == 2147483647 &&
               INT_MIN == (-2147483647 - 1),
               "error_handling2 requires a 32-bit "
               "two's-complement int");

// is_valid_int returns 1 if the len characters at s are an
// optional '-' followed by one or more digits. It returns 0
// otherwise.
static int is_valid_int(const char *s, int len) {
    if (len <= 0) return 0;
    int start = 0;
    if (s[0] == '-') {
        if (len == 1) return 0;  // A lone '-' is not a number.
        start = 1;
    }
    for (int i = start; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}

// parse_int converts the len characters at s to an int. The
// characters must already be valid for is_valid_int.
// parse_int stores the value in *out and returns 0. It
// returns -1, and does not change *out, if the value does
// not fit in an int.
//
// The function checks the limit before each multiplication,
// in unsigned arithmetic. A check after the multiplication
// would come too late: a long string of digits overflows an
// accumulator of any width.
static int parse_int(const char *s, int len, int *out) {
    unsigned int result = 0;
    int negative = s[0] == '-';
    int start = negative ? 1 : 0;
    /* The magnitude of INT_MIN is INT_MAX + 1. */
    unsigned int limit = negative ? (unsigned int)INT_MAX + 1u
                                  : (unsigned int)INT_MAX;
    for (int i = start; i < len; i++) {
        unsigned int digit = (unsigned int)(s[i] - '0');
        /* result * 10 + digit must not exceed the limit. */
        if (result > (limit - digit) / 10u) {
            return -1;
        }
        result = result * 10u + digit;
    }
    if (negative) {
        if (result == (unsigned int)INT_MAX + 1u) {
            *out = INT_MIN;
        } else {
            *out = -(int)result;
        }
    } else {
        *out = (int)result;
    }
    return 0;
}

// read_pair parses input and stores the two numbers in *a
// and *b. Its contract is at the top of the file.
int read_pair(const char *input, int *a, int *b) {
    // Find the first comma.
    const char *comma = NULL;
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == ',') {
            comma = &input[i];
            break;
        }
    }

    int first_len = (int)(comma - input);
    int second_len = (int)strlen(comma + 1);

    is_valid_int(input, first_len);
    if (parse_int(input, first_len, a) != 0) return -3;

    is_valid_int(comma + 1, second_len);
    if (parse_int(comma + 1, second_len, b) != 0) return -4;

    return 0;
}

int main(void) {
    int a, b;
    int err;

    err = read_pair("42,17", &a, &b);
    printf("\"42,17\" -> a=%d, b=%d (err=%d)\n", a, b, err);

    // The next calls are not safe before read_pair is fixed.
    // Remove the comment marks after you fix it.
    // err = read_pair("hello", &a, &b);
    // printf("\"hello\" -> err=%d\n", err);
    //
    // err = read_pair("", &a, &b);
    // printf("\"\" -> err=%d\n", err);

    return 0;
}
