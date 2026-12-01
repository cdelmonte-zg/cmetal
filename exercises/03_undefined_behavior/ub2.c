// ub2.c - Order of evaluation
//
// fill_sequence fills an array with consecutive values.
// copy_ints copies an array.
//
// The file does not compile.
//
// TODO: fix fill_sequence and copy_ints.

#include <stdio.h>

// fill_sequence fills arr[0..n-1] with start, start + 1,
// start + 2, and so on.
void fill_sequence(int *arr, int n, int start) {
    int i = 0;
    while (i < n) {
        arr[i++] = start + i;
    }
}

// copy_ints copies src[0..n-1] into dst[0..n-1].
void copy_ints(const int *src, int *dst, int n) {
    int i = 0;
    while (i < n) {
        dst[i] = src[i++];
    }
}

int main(void) {
    int arr[5];
    fill_sequence(arr, 5, 10);
    printf("fill_sequence(5, start=10): ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int src[4] = {1, 2, 3, 4};
    int dst[4] = {0, 0, 0, 0};
    copy_ints(src, dst, 4);
    printf("copy_ints: ");
    for (int i = 0; i < 4; i++) {
        printf("%d ", dst[i]);
    }
    printf("\n");

    return 0;
}
