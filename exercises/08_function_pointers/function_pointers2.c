// function_pointers2.c - Comparators and generic sorting
//
// bubble_sort sorts an array of elements of any size. base
// points to the first element. count is the number of
// elements. size is the size of one element in bytes, and
// it must be greater than 0. cmp compares two elements and
// returns a negative value, 0 or a positive value, like the
// comparator of qsort.
//
// The contract of bubble_sort changes in this exercise:
//
//     int bubble_sort(void *base, size_t count, size_t size,
//                     int (*cmp)(const void *, const void *));
//
// bubble_sort returns 0 on success. It returns -1 if it
// cannot allocate memory, and then the array is unchanged.
//
// bubble_sort must allocate with CMETAL_MALLOC. The tests
// use CMETAL_MALLOC to make an allocation fail.
//
// The file does not compile: main and the tests already call
// the new contract.
//
// TODO: fix bubble_sort.

#include <stdio.h>
#include <stdlib.h>
#include "cmetal_alloc.h"
#include <string.h>
#include <stddef.h>

// cmp_int_asc compares two ints for ascending order.
int cmp_int_asc(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ia > ib) - (ia < ib);
}

// cmp_int_desc compares two ints for descending order.
int cmp_int_desc(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ib > ia) - (ib < ia);
}

// big_record_t is a large element for main and the tests.
typedef struct {
    char label[80];
    int key;
} big_record_t;

// cmp_big_record_key compares two big_record_t by key, for
// ascending order.
int cmp_big_record_key(const void *a, const void *b) {
    int ka = ((const big_record_t *)a)->key;
    int kb = ((const big_record_t *)b)->key;
    return (ka > kb) - (ka < kb);
}

// The contract of bubble_sort is at the top of the file.
void bubble_sort(void *base, size_t count, size_t size,
                 int (*cmp)(const void *, const void *)) {
    unsigned char tmp[64];
    for (size_t i = 0; i < count; i++) {
        for (size_t j = 0; j + 1 < count - i; j++) {
            void *elem_j   = (int *)base + j * size;
            void *elem_j1  = (int *)base + (j + 1) * size;
            if (cmp(elem_j, elem_j1) > 0) {
                memcpy(tmp, elem_j, size);
                memcpy(elem_j, elem_j1, size);
                memcpy(elem_j1, tmp, size);
            }
        }
    }
}

int main(void) {
    int nums[] = {5, 3, 8, 1, 9, 2};
    int len = sizeof(nums) / sizeof(nums[0]);

    if (bubble_sort(nums, (size_t)len, sizeof(int),
                    cmp_int_asc) != 0) {
        printf("Sort failed!\n");
        return 1;
    }

    printf("Sorted ascending: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    big_record_t recs[3] = {
        {"gamma", 3},
        {"alpha", 1},
        {"beta", 2},
    };
    if (bubble_sort(recs, 3, sizeof(big_record_t),
                    cmp_big_record_key) != 0) {
        printf("Sort failed!\n");
        return 1;
    }

    printf("Sorted records:   ");
    for (int i = 0; i < 3; i++) {
        printf("%s ", recs[i].label);
    }
    printf("\n");

    return 0;
}
