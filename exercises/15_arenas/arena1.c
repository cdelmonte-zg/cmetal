// arena1.c - Arena allocation
//
// An arena is an allocator that takes memory from one block.
// arena_alloc returns the next free bytes of the block and
// moves a cursor forward. arena_reset moves the cursor back
// to the start, so it releases all the allocations at once.
//
// Request handlers in a server, passes of a parser and
// frames of a game loop use arenas for memory that they need
// for a short time.
//
// The contract of arena_alloc:
// - The function returns a pointer that is aligned for every
//   type with a fundamental alignment. That alignment is
//   ARENA_ALIGN.
// - The function returns NULL when the request does not fit
//   in the block. The arena is then unchanged and still
//   works.
// - The function returns NULL for every size that does not
//   fit, including SIZE_MAX.
//
// main may crash. Six tests fail.
//
// TODO: fix arena_alloc.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

typedef struct {
    uint8_t *block;
    size_t capacity;
    size_t used;
} Arena;

// ARENA_ALIGN is the alignment that fits every C type with a
// fundamental alignment. Types with a larger alignment,
// declared with _Alignas, are outside this exercise.
#define ARENA_ALIGN _Alignof(max_align_t)

// arena_init allocates the block of a. It returns 0, or -1
// if the allocation fails.
int arena_init(Arena *a, size_t capacity) {
    a->block = CMETAL_MALLOC(capacity);
    if (!a->block) {
        return -1;
    }
    a->capacity = capacity;
    a->used = 0;
    return 0;
}

// The contract of arena_alloc is at the top of the file.
void *arena_alloc(Arena *a, size_t size) {
    void *p = a->block + a->used;
    a->used += size;
    return p;
}

// arena_reset releases all the allocations at once. The arena
// uses the same block again.
void arena_reset(Arena *a) {
    a->used = 0;
}

// arena_destroy frees the block of a.
void arena_destroy(Arena *a) {
    free(a->block);
    a->block = NULL;
    a->capacity = 0;
    a->used = 0;
}

int main(void) {
    Arena a;
    if (arena_init(&a, 64) != 0) {
        return 1;
    }

    // main allocates 1 byte and then a double. The pointer to
    // the double must be aligned.
    char *tag = arena_alloc(&a, 1);
    *tag = 'x';
    double *d = arena_alloc(&a, sizeof(double));
    *d = 3.14;
    printf("tag=%c d=%g\n", *tag, *d);

    // A request of 128 bytes does not fit in a block of 64
    // bytes. arena_alloc must return NULL.
    char *big = arena_alloc(&a, 128);
    if (big == NULL) {
        printf("128 bytes: refused\n");
    } else {
        memset(big, 0, 128);
        printf("128 bytes: accepted\n");
    }

    arena_destroy(&a);
    return 0;
}
