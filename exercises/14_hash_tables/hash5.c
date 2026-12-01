// hash5.c - String interning
//
// A Pool keeps one copy of each distinct string. pool_intern
// returns the pointer to the copy that the pool keeps for
// the contents of s. Two strings with the same contents get
// the same pointer, so a program can compare interned
// strings with ==.
//
// This pool searches its strings one by one. A pool with many
// strings would use a hash table for the search.
//
// Symbol tables, configuration keys, log field names and
// protocol atoms use interning, because they repeat the same
// short strings many times.
//
// The contract of pool_intern:
// - The function returns the same pointer for every string
//   with the same contents.
// - The returned string stays valid and unchanged until
//   pool_free, whatever the caller does with s afterwards.
// - The function returns NULL if an allocation fails, and
//   then the pool is unchanged.
// - The function allocates with CMETAL_MALLOC and
//   CMETAL_REALLOC. The tests use them to make an
//   allocation fail.
//
// main may crash. The tests may crash.
//
// TODO: fix pool_intern.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cmetal_alloc.h"

typedef struct {
    char **items; /* The pool owns these strings. */
    size_t count;
    size_t capacity;
} Pool;

// pool_init makes p an empty pool.
void pool_init(Pool *p) {
    p->items = NULL;
    p->count = 0;
    p->capacity = 0;
}

// pool_free frees every string of p and makes p empty.
void pool_free(Pool *p) {
    for (size_t i = 0; i < p->count; i++) {
        free(p->items[i]);
    }
    free(p->items);
    pool_init(p);
}

// The contract of pool_intern is at the top of the file.
const char *pool_intern(Pool *p, const char *s) {
    if (p->count == p->capacity) {
        size_t new_cap = p->capacity == 0 ? 8 : p->capacity * 2;
        char **fresh = CMETAL_REALLOC(p->items,
                                      new_cap * sizeof(char *));
        if (!fresh) {
            return NULL;
        }
        p->items = fresh;
        p->capacity = new_cap;
    }
    p->items[p->count] = (char *)s;
    p->count++;
    return p->items[p->count - 1];
}

int main(void) {
    Pool pool;
    pool_init(&pool);

    // main interns the contents of buf and then writes another
    // string into buf.
    char buf[16];
    snprintf(buf, sizeof(buf), "port");
    const char *canonical = pool_intern(&pool, buf);
    snprintf(buf, sizeof(buf), "path");

    const char *again = pool_intern(&pool, "port");
    printf("first: \"%s\"  second: \"%s\"  same pointer: %s\n",
           canonical ? canonical : "(null)",
           again ? again : "(null)",
           canonical == again ? "yes" : "no");

    pool_free(&pool);
    return 0;
}
