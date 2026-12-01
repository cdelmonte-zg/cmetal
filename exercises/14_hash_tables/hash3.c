// hash3.c - Deletion in a hash table
//
// Table is a hash table with 8 slots and linear probing. A
// key that finds its home slot occupied goes to the next
// free slot. table_get searches from the home slot of a key
// until it finds the key or an empty slot.
//
// Caches, session tables and connection registries are
// tables that must also remove keys.
//
// The contract of the functions:
// - table_delete removes a key and returns 0. It returns -1
//   if the key is not in the table.
// - After table_delete, table_get still finds every other
//   key.
// - table_put can use the slot of a removed key again. A
//   table that removes as many keys as it inserts never
//   becomes full.
// - table_put never stores the same key twice.
//
// The keys "size", "time" and "val" have home slot 4.
//
// One test fails.
//
// TODO: fix table_delete. Change table_put and table_get too,
// if the contract requires it.

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define TABLE_CAPACITY 8

#define SLOT_EMPTY 0
#define SLOT_USED 1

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
    int state;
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
    for (uint32_t n = 0; n < TABLE_CAPACITY; n++) {
        Entry *e = &t->entries[(start + n) % TABLE_CAPACITY];
        if (e->state != SLOT_USED) {
            e->key = key;
            e->value = value;
            e->state = SLOT_USED;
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
    uint32_t start = fnv1a(key) % TABLE_CAPACITY;
    for (uint32_t n = 0; n < TABLE_CAPACITY; n++) {
        const Entry *e =
            &t->entries[(start + n) % TABLE_CAPACITY];
        if (e->state == SLOT_EMPTY) {
            return -1;  // An empty slot ends the search.
        }
        if (e->state == SLOT_USED && strcmp(e->key, key) == 0) {
            *out = e->value;
            return 0;
        }
    }
    return -1;
}

// The contract of table_delete is at the top of the file.
int table_delete(Table *t, const char *key) {
    uint32_t start = fnv1a(key) % TABLE_CAPACITY;
    for (uint32_t n = 0; n < TABLE_CAPACITY; n++) {
        Entry *e = &t->entries[(start + n) % TABLE_CAPACITY];
        if (e->state == SLOT_EMPTY) {
            return -1;
        }
        if (e->state == SLOT_USED && strcmp(e->key, key) == 0) {
            e->state = SLOT_EMPTY;
            e->key = NULL;
            return 0;
        }
    }
    return -1;
}

int main(void) {
    Table t;
    table_init(&t);
    table_put(&t, "size", 1);
    table_put(&t, "time", 2); /* same home slot as "size" */

    table_delete(&t, "size");

    int v = 0;
    if (table_get(&t, "time", &v) == 0) {
        printf("time = %d\n", v);
    } else {
        printf("time = not found\n");
    }
    return 0;
}
