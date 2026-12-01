// memory2.c - Realloc patterns
//
// DynArray is an array of int that grows when it is full.
//
// The contract of dynarray_push changes in this exercise:
//
//     int dynarray_push(DynArray *da, int value);
//
// dynarray_push returns 0 on success. It returns -1 if the
// array cannot grow, and then the array is unchanged: same
// items, same count, same capacity.
//
// dynarray_push must allocate with CMETAL_REALLOC. The tests
// use CMETAL_REALLOC to make an allocation fail.
//
// The file does not compile: main and the tests already call
// the new contract.
//
// TODO: fix dynarray_create and dynarray_push.

#include <stdio.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

typedef struct {
    int *items;
    int count;
    int capacity;
} DynArray;

// dynarray_create creates an empty array with room for
// initial_cap values. It returns NULL if initial_cap is less
// than 1 or if an allocation fails.
DynArray *dynarray_create(int initial_cap) {
    if (initial_cap < 1) return NULL;
    DynArray *da = malloc(sizeof(DynArray));
    if (!da) return NULL;
    da->items = malloc(sizeof(int) * (size_t)initial_cap);
    if (!da->items) {
        free(da);
        return NULL;
    }
    return da;
}

// dynarray_push appends value to da. Its contract is at the
// top of the file.
void dynarray_push(DynArray *da, int value) {
    if (da->count >= da->capacity) {
        int new_cap = da->capacity * 2;
        da->items = CMETAL_REALLOC(da->items,
            sizeof(int) * (size_t)new_cap);
        da->capacity = new_cap;
    }
    da->items[da->count] = value;
    da->count++;
}

// dynarray_get returns the value at index. It returns -1 if
// index is out of range.
int dynarray_get(const DynArray *da, int index) {
    if (index < 0 || index >= da->count) {
        return -1;
    }
    return da->items[index];
}

// dynarray_destroy frees da. da can be NULL.
void dynarray_destroy(DynArray *da) {
    if (!da) return;
    free(da->items);
    free(da);
}

int main(void) {
    DynArray *arr = dynarray_create(2);
    if (!arr) {
        printf("Allocation failed!\n");
        return 1;
    }

    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        if (dynarray_push(arr, values[i]) != 0) {
            printf("Push failed!\n");
            dynarray_destroy(arr);
            return 1;
        }
    }

    printf("DynArray contents:\n");
    for (int i = 0; i < arr->count; i++) {
        printf("  [%d] = %d\n", i, dynarray_get(arr, i));
    }

    dynarray_destroy(arr);
    return 0;
}
