// const2.c - Pointers and const
//
// const can qualify the object that a pointer points to, the
// pointer itself, or both:
//   const int *p        *p is read-only, and p can change.
//   int *const p        *p can change, and p is read-only.
//   const int *const p  *p and p are both read-only.
//
// find_first returns a pointer to the first element of an
// array that is equal to a target value. array_fill sets
// every element of an array to one value.
//
// The tests pass a const array to find_first. A caller of
// find_first cannot write to the array through the pointer
// that the function returns.
//
// main may appear to work. The tests do not compile.
//
// TODO: fix find_first and array_fill.

#include <stdio.h>
#include <stddef.h>

// find_first returns a pointer to the first element of arr
// that is equal to target. It returns NULL if there is none.
int *find_first(int *arr, int len, int target) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == target) {
            return &arr[i];
        }
    }
    return NULL;
}

// array_fill sets the len elements of arr to value.
void array_fill(int *arr, int len, int value) {
    for (int i = 0; i < len; i++) {
        *arr = value;
        arr++;
    }
    *arr = 0;
}

int main(void) {
    int data[] = {10, 20, 30, 40, 50};
    int *found = find_first(data, 5, 30);
    if (found) {
        printf("Found 30 at offset %td\n", found - data);
    }

    int buf[4] = {0};
    array_fill(buf, 4, 7);
    for (int i = 0; i < 4; i++) {
        printf("buf[%d] = %d\n", i, buf[i]);
    }

    return 0;
}
