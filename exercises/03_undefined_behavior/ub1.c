// ub1.c - Signed integer overflow
//
// safe_add stores a + b in *result and returns 0. It returns
// -1 when a + b does not fit in an int.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix safe_add.

#include <stdio.h>
#include <limits.h>

// safe_add stores a + b in *result and returns 0. It returns
// -1 if a + b does not fit in an int.
int safe_add(int a, int b, int *result) {
    *result = a + b;
    if (a > 0 && b > 0 && *result < 0) {
        return -1;
    }
    if (a < 0 && b < 0 && *result > 0) {
        return -1;
    }
    return 0;
}

int main(void) {
    int result;

    if (safe_add(INT_MAX, 1, &result) != 0) {
        printf("Overflow detected! "
               "INT_MAX + 1 would overflow.\n");
    } else {
        printf("Result: %d\n", result);
    }

    if (safe_add(100, 200, &result) == 0) {
        printf("100 + 200 = %d\n", result);
    }

    return 0;
}
