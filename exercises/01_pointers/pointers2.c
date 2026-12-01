// pointers2.c - Pointer arithmetic
//
// If p points to an element of an int array, p + 1 points to
// the next element.
//
// swap exchanges the values of two ints. reverse_array
// reverses an array in place and calls swap.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix swap and reverse_array.

#include <stdio.h>

// swap exchanges the values of *a and *b.
void swap(int *a, int *b) {
    *a = *b;
    *b = *a;
}

// reverse_array reverses the first len elements of arr in
// place. len can be 0.
void reverse_array(int *arr, int len) {
    int *left = arr;
    int *right = arr + len;
    while (left < right) {
        swap(left, right);
        left++;
        right--;
    }
}

int main(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int len = sizeof(arr) / sizeof(arr[0]);

    reverse_array(arr, len);

    printf("Reversed: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
