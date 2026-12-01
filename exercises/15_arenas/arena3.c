// arena3.c - Arena lifetimes
//
// handle_request parses a line of the form "name=value" and
// returns the value. It first checks the name with
// name_is_valid. That function needs a terminated string, so
// handle_request copies the name into the arena scratch.
//
// The arena holds the temporary data of one request. The
// caller destroys the arena when the request is over, and
// uses the returned value after that.
//
// Servers, callback interfaces and pipeline stages have the
// same boundary between the memory of one request and the
// memory of its result.
//
// The contract of handle_request:
// - The function returns the value as a string allocated
//   with CMETAL_MALLOC. The caller owns the string and frees
//   it with free.
// - The returned string stays valid after arena_destroy.
// - The function returns NULL if the line has no '=', if the
//   name is not valid, or if an allocation fails.
//
// main may crash. The tests may crash.
//
// TODO: fix handle_request.

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

typedef struct {
    uint8_t *block;
    size_t capacity;
    size_t used;
} Arena;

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

// arena_alloc returns size bytes aligned to ARENA_ALIGN. It
// returns NULL if the request does not fit.
void *arena_alloc(Arena *a, size_t size) {
    size_t start = a->used + (ARENA_ALIGN - 1);
    start &= ~(ARENA_ALIGN - 1);
    if (size > a->capacity || start > a->capacity - size) {
        return NULL;
    }
    void *p = a->block + start;
    a->used = start + size;
    return p;
}

// arena_destroy frees the block of a.
void arena_destroy(Arena *a) {
    free(a->block);
    a->block = NULL;
    a->capacity = 0;
    a->used = 0;
}

// arena_owns returns true if p points into the block of a.
// It compares pointers as integers. That conversion is
// implementation-defined, and it works on the platforms that
// cmetal supports. Only the tests call this function.
bool arena_owns(const Arena *a, const void *p) {
    uintptr_t lo = (uintptr_t)a->block;
    uintptr_t x = (uintptr_t)p;
    return a->block != NULL && x >= lo && x < lo + a->capacity;
}

// arena_strdup copies the first len characters of s into the
// arena. It returns NULL if the copy does not fit.
static char *arena_strdup(Arena *a, const char *s, size_t len) {
    char *copy = arena_alloc(a, len + 1);
    if (!copy) {
        return NULL;
    }
    memcpy(copy, s, len);
    copy[len] = '\0';
    return copy;
}

// name_is_valid returns true if name is not empty and has
// only letters, digits and '_'.
static bool name_is_valid(const char *name) {
    if (name[0] == '\0') {
        return false;
    }
    for (const char *p = name; *p != '\0'; p++) {
        bool letter = (*p >= 'a' && *p <= 'z') ||
                      (*p >= 'A' && *p <= 'Z');
        bool digit = *p >= '0' && *p <= '9';
        if (!letter && !digit && *p != '_') {
            return false;
        }
    }
    return true;
}

// The contract of handle_request is at the top of the file.
char *handle_request(Arena *scratch, const char *line) {
    const char *eq = line;
    while (*eq != '=') {
        eq++;
    }

    // name_is_valid needs a terminated string, and the name in
    // line ends with '='. The copy is temporary data, so it
    // goes in the arena.
    size_t name_len = (size_t)(eq - line);
    char *name = arena_strdup(scratch, line, name_len);
    if (!name || !name_is_valid(name)) {
        return NULL;
    }

    size_t value_len = strlen(eq + 1);
    char *value = arena_strdup(scratch, eq + 1, value_len);
    return value;
}

int main(void) {
    Arena scratch;
    if (arena_init(&scratch, 256) != 0) {
        return 1;
    }

    char *value = handle_request(&scratch, "user=admin");
    if (!value) {
        arena_destroy(&scratch);
        return 1;
    }

    // The request is over, so main destroys its arena.
    arena_destroy(&scratch);

    // main uses the value after the arena is gone.
    printf("value: %s\n", value);
    free(value);
    return 0;
}
