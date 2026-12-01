// error_handling1.c - Return codes
//
// safe_divide computes a / b and safe_modulo computes a % b.
// Each function stores the value in *result and returns a
// code from enum math_error.
//
// The contract of both functions:
// - The function returns MATH_OK when it stores a value.
// - The function returns MATH_DIV_ZERO when b is 0.
// - The function returns MATH_OVERFLOW when the quotient
//   a / b does not fit in an int.
// - The function does not change *result when it returns an
//   error.
//
// The tests may crash.
//
// TODO: fix safe_divide and safe_modulo.

#include <stdio.h>
#include <limits.h>

enum math_error {
    MATH_OK       =  0,
    MATH_DIV_ZERO = -1,
    MATH_OVERFLOW = -2
};

// safe_divide stores a / b in *result. Its contract is at
// the top of the file.
int safe_divide(int a, int b, int *result) {
    *result = a / b;
    return MATH_OK;
}

// safe_modulo stores a % b in *result. Its contract is at
// the top of the file.
int safe_modulo(int a, int b, int *result) {
    *result = a % b;
    return MATH_OK;
}

int main(void) {
    int result;
    int err;

    err = safe_divide(10, 3, &result);
    printf("10 / 3 = %d (err=%d)\n", result, err);

    // The next two lines divide by zero. Remove the comment
    // marks after you fix safe_divide.
    // err = safe_divide(10, 0, &result);
    // printf("10 / 0: err=%d\n", err);

    err = safe_modulo(10, 3, &result);
    printf("10 %% 3 = %d (err=%d)\n", result, err);

    return 0;
}
