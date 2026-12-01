// hash4.c - Growing a hash table
//
// Table is a hash table with linear probing and an array
// that grows. The home slot of a key is its hash modulo the
// capacity. When more than 75% of the slots are in use,
// table_put doubles the capacity.
//
// Connection maps, symbol indexes and sets of unique values
// are tables that grow in this way.
//
// The contract of the functions:
// - After the table grows, table_get still finds every key.
// - table_put returns 0. It returns -1 if an allocation
//   fails, and then the table is unchanged and still works.
// - An update of a key that is already in the table needs no
//   new slot. It never makes the table grow, and it never
//   fails.
// - The table allocates with CMETAL_MALLOC. The tests use
//   CMETAL_MALLOC to make an allocation fail.
//
// The key "size" has home slot 4 when the capacity is 8, and
// home slot 12 when the capacity is 16.
//
// Two tests fail.
//
// TODO: fix table_grow and table_put.

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

#define FNV_OFFSET 2166136261u
#define FNV_PRIME 16777619u

// fnv1a returns the 32-bit FNV-1a hash of the string s.
static uint32_t fnv1a(const char *s) {
    uint32_t hash = FNV_OFFSET;
    for (const char *p = s; *p != '\0'; p++) {
        hash ^= (uint8_t)*p;
        hash *= FNV_PRIME;
    }
    return hash;
}

typedef struct {
    const char *key; /* not owned; NULL in an empty slot */
    int value;
} Entry;

typedef struct {
    Entry *entries;
    size_t capacity;
    size_t count;
} Table;

#define INITIAL_CAPACITY 8

// table_init makes t an empty table with 8 slots. It returns
// 0, or -1 if the allocation fails.
int table_init(Table *t) {
    t->entries =
        CMETAL_MALLOC(INITIAL_CAPACITY * sizeof(Entry));
    if (!t->entries) {
        return -1;
    }
    memset(t->entries, 0, INITIAL_CAPACITY * sizeof(Entry));
    t->capacity = INITIAL_CAPACITY;
    t->count = 0;
    return 0;
}

// table_free frees the array of t.
void table_free(Table *t) {
    free(t->entries);
    t->entries = NULL;
    t->capacity = 0;
    t->count = 0;
}

// table_grow doubles the capacity of t. It returns 0, or -1
// if the allocation fails.
static int table_grow(Table *t) {
    size_t new_cap = t->capacity * 2;
    Entry *fresh = CMETAL_MALLOC(new_cap * sizeof(Entry));
    if (!fresh) {
        return -1;
    }
    memset(fresh, 0, new_cap * sizeof(Entry));
    memcpy(fresh, t->entries, t->capacity * sizeof(Entry));
    t->entries = fresh;
    t->capacity = new_cap;
    return 0;
}

// The contract of table_put is at the top of the file.
int table_put(Table *t, const char *key, int value) {
    if ((t->count + 1) * 4 > t->capacity * 3) {
        if (table_grow(t) != 0) {
            return -1;
        }
    }
    uint32_t start = fnv1a(key) % (uint32_t)t->capacity;
    for (size_t n = 0; n < t->capacity; n++) {
        Entry *e = &t->entries[(start + n) % t->capacity];
        if (e->key == NULL) {
            e->key = key;
            e->value = value;
            t->count++;
            return 0;
        }
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return 0;
        }
    }
    // The table always has a free slot, so the program does
    // not reach this line.
    return -1;
}

// The contract of table_get is at the top of the file.
int table_get(const Table *t, const char *key, int *out) {
    uint32_t start = fnv1a(key) % (uint32_t)t->capacity;
    for (size_t n = 0; n < t->capacity; n++) {
        const Entry *e = &t->entries[(start + n) % t->capacity];
        if (e->key == NULL) {
            return -1;
        }
        if (strcmp(e->key, key) == 0) {
            *out = e->value;
            return 0;
        }
    }
    return -1;
}

int main(void) {
    Table t;
    if (table_init(&t) != 0) {
        return 1;
    }
    const char *keys[] = {"size", "time", "port", "path",
                          "name", "user", "mode"};
    for (int i = 0; i < 7; i++) {
        if (table_put(&t, keys[i], i) != 0) {
            printf("put failed\n");
            table_free(&t);
            return 1;
        }
    }
    printf("capacity after 7 inserts: %zu\n", t.capacity);
    int v = 0;
    for (int i = 0; i < 7; i++) {
        if (table_get(&t, keys[i], &v) == 0) {
            printf("%s = %d\n", keys[i], v);
        } else {
            printf("%s = not found\n", keys[i]);
        }
    }
    table_free(&t);
    return 0;
}
