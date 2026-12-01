// function_pointers1.c - Callbacks
//
// array_map replaces each element of an array with the value
// that fn returns for that element. array_apply calls fn on
// each element and does not change the array.
//
// All four tests fail.
//
// TODO: fix array_map.

#include <stdio.h>

int square(int x) {
    return x * x;
}

int negate(int x) {
    return -x;
}

int double_val(int x) {
    return x * 2;
}

// array_map replaces each element x of arr with fn(x).
void array_map(int *arr, int len, int (*fn)(int)) {
    for (int i = 0; i < len; i++) {
        fn(arr[i]);
    }
}

// array_apply calls fn(x) for each element x of arr.
void array_apply(const int *arr, int len, void (*fn)(int)) {
    for (int i = 0; i < len; i++) {
        fn(arr[i]);
    }
}

static void print_element(int x) {
    printf("%d ", x);
}

int main(void) {
    int numbers[] = {1, 2, 3, 4, 5};
    int len = sizeof(numbers) / sizeof(numbers[0]);

    printf("Original: ");
    array_apply(numbers, len, print_element);
    printf("\n");

    array_map(numbers, len, square);
    printf("Squared:  ");
    array_apply(numbers, len, print_element);
    printf("\n");

    array_map(numbers, len, negate);
    printf("Negated:  ");
    array_apply(numbers, len, print_element);
    printf("\n");

    return 0;
}
