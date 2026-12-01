// arena2.c - Growing arenas
//
// This arena takes memory from blocks of ARENA_BLOCK_SIZE
// bytes. When a request does not fit in the current block,
// arena_alloc allocates a new block. The blocks form a
// linked list, and arena_destroy frees every block of the
// list.
//
// A parser or a batch job that does not know its total size
// in advance uses an arena that grows.
//
// The contract of arena_alloc:
// - The function serves every request of up to
//   ARENA_BLOCK_SIZE bytes.
// - The function returns NULL for a request of more than
//   ARENA_BLOCK_SIZE bytes.
// - The function returns NULL if the allocation of a new
//   block fails. The arena still works afterwards.
// - The memory that the arena returned stays valid until
//   arena_destroy, and arena_destroy frees all of it.
// - The arena allocates with CMETAL_MALLOC. The tests use
//   CMETAL_MALLOC to make an allocation fail.
//
// main may crash. Two tests fail.
//
// TODO: fix arena_alloc.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

#define ARENA_BLOCK_SIZE 64
#define ARENA_ALIGN _Alignof(max_align_t)

typedef struct Block {
    struct Block *next; /* the previous block, or NULL */
    size_t used;
    /* data is a C11 flexible array member: the bytes of the
     * block follow the struct in the same allocation. data
     * must start at an aligned address. Without _Alignas, an
     * array of uint8_t has alignment 1. */
    _Alignas(max_align_t) uint8_t data[];
} Block;

_Static_assert(offsetof(Block, data) % ARENA_ALIGN == 0,
               "arena payload must be suitably aligned");

typedef struct {
    Block *head; /* the newest block: arena_alloc uses it */
} Arena;

// block_new allocates an empty block. It returns NULL if the
// allocation fails.
static Block *block_new(void) {
    Block *b = CMETAL_MALLOC(sizeof(Block) + ARENA_BLOCK_SIZE);
    if (!b) {
        return NULL;
    }
    b->next = NULL;
    b->used = 0;
    return b;
}

// arena_init allocates the first block of a. It returns 0,
// or -1 if the allocation fails.
int arena_init(Arena *a) {
    a->head = block_new();
    return a->head ? 0 : -1;
}

// The contract of arena_alloc is at the top of the file.
void *arena_alloc(Arena *a, size_t size) {
    size_t start = a->head->used + (ARENA_ALIGN - 1);
    start &= ~(ARENA_ALIGN - 1);
    if (start > ARENA_BLOCK_SIZE - size) {
        Block *fresh = block_new();
        if (!fresh) {
            return NULL;
        }
        a->head = fresh;
        start = 0;
    }
    void *p = a->head->data + start;
    a->head->used = start + size;
    return p;
}

// arena_destroy frees every block of a.
void arena_destroy(Arena *a) {
    Block *b = a->head;
    while (b) {
        Block *next = b->next;
        free(b);
        b = next;
    }
    a->head = NULL;
}

int main(void) {
    Arena a;
    if (arena_init(&a) != 0) {
        return 1;
    }

    // These allocations need several blocks. arena_destroy
    // must free all of them.
    for (int i = 0; i < 10; i++) {
        char *p = arena_alloc(&a, 40);
        if (!p) {
            printf("alloc %d failed\n", i);
            arena_destroy(&a);
            return 1;
        }
        memset(p, i, 40);
    }
    printf("10 x 40 bytes in several blocks: ok\n");

    // No block can hold this request. arena_alloc must return
    // NULL.
    char *big = arena_alloc(&a, ARENA_BLOCK_SIZE + 1);
    if (big == NULL) {
        printf("oversized request: refused\n");
    } else {
        memset(big, 0, ARENA_BLOCK_SIZE + 1);
        printf("oversized request: accepted\n");
    }

    arena_destroy(&a);
    return 0;
}
