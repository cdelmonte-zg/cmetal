// ub_lab3.c - Undefined behavior lab 3
//
// IntVec is a growable array of int. sum_after_push
// pushes new elements to an IntVec. It then returns the sum
// of the new elements and of one element that was already
// in the IntVec.
//
// main may appear to work. Some tests may fail. The sanitizer
// step fails.
//
// TODO: fix sum_after_push.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int count;
    int capacity;
} IntVec;

IntVec *intvec_new(int capacity) {
    IntVec *v = malloc(sizeof(IntVec));
    if (!v) return NULL;
    v->data = malloc(sizeof(int) * (size_t)capacity);
    if (!v->data) {
        free(v);
        return NULL;
    }
    v->count = 0;
    v->capacity = capacity;
    return v;
}

// intvec_push appends value to v. It ends the program if
// the allocation fails.
void intvec_push(IntVec *v, int value) {
    if (v->count >= v->capacity) {
        v->capacity *= 2;
        int *new_data = realloc(v->data,
            sizeof(int) * (size_t)v->capacity);
        if (!new_data) {
            abort();
        }
        v->data = new_data;
    }
    v->data[v->count] = value;
    v->count++;
}

void intvec_free(IntVec *v) {
    free(v->data);
    free(v);
}

// sum_after_push pushes num_extra elements (10, 20,
// 30, ...) to v. It returns v->data[index] plus the sum of
// the pushed elements.
int sum_after_push(IntVec *v, int index,
                           int num_extra) {
    int *saved = &v->data[index];

    int old_count = v->count;
    for (int i = 0; i < num_extra; i++) {
        intvec_push(v, (i + 1) * 10);
    }

    int sum = *saved;

    for (int i = old_count; i < v->count; i++) {
        sum += v->data[i];
    }
    return sum;
}

int main(void) {
    IntVec *v = intvec_new(2);
    intvec_push(v, 100);
    intvec_push(v, 200);

    // Push 4 more elements: 10, 20, 30, 40.
    int result = sum_after_push(v, 0, 4);
    printf("Sum: %d\n", result);

    intvec_free(v);
    return 0;
}
