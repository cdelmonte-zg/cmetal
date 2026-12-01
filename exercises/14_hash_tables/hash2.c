// hash2.c - Open addressing
//
// Table is a hash table with 8 slots and no allocation. The
// hash of a key selects its home slot. If another key
// occupies the home slot, the table uses linear probing: it
// tries the next slot, and then the one after that. After
// the last slot, the next slot is slot 0.
//
// Routing tables, device registries and other small maps
// that must not allocate memory use tables of this kind.
//
// table_put inserts a key or updates its value. It returns
// 0, or -1 if the table is full. table_get stores the value
// of a key in *out and returns 0. It returns -1, and does
// not change *out, if the key is not in the table.
//
// The keys "size" and "time" have home slot 4. The keys
// "port", "path" and "name" have home slot 6.
//
// Two tests fail.
//
// TODO: fix table_put and table_get.

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define TABLE_CAPACITY 8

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
    const char *key; /* The table does not own the key. */
    int value;
    bool used;
} Entry;

typedef struct {
    Entry entries[TABLE_CAPACITY];
} Table;

// table_init makes t an empty table.
void table_init(Table *t) {
    memset(t, 0, sizeof(*t));
}

// The contract of table_put is at the top of the file.
int table_put(Table *t, const char *key, int value) {
    uint32_t start = fnv1a(key) % TABLE_CAPACITY;
    for (uint32_t i = start; i < TABLE_CAPACITY; i++) {
        Entry *e = &t->entries[i];
        if (!e->used) {
            e->key = key;
            e->value = value;
            e->used = true;
            return 0;
        }
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return 0;
        }
    }
    return -1;
}

// The contract of table_get is at the top of the file.
int table_get(const Table *t, const char *key, int *out) {
    const Entry *e = &t->entries[fnv1a(key) % TABLE_CAPACITY];
    if (e->used && strcmp(e->key, key) == 0) {
        *out = e->value;
        return 0;
    }
    return -1;
}

int main(void) {
    Table t;
    table_init(&t);
    table_put(&t, "port", 8080);
    table_put(&t, "path", 1);  /* home slot 6, like "port" */
    table_put(&t, "name", 2);  /* home slot 6 too */

    int v = 0;
    const char *keys[] = {"port", "path", "name"};
    for (int i = 0; i < 3; i++) {
        if (table_get(&t, keys[i], &v) == 0) {
            printf("%s = %d\n", keys[i], v);
        } else {
            printf("%s = not found\n", keys[i]);
        }
    }
    return 0;
}
