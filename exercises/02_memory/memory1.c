// memory1.c - Dynamic memory management
//
// StringList is a growable array of strings. stringlist_add
// stores a copy of each string. my_strdup makes the copy.
//
// The contract of the functions:
// - stringlist_new returns NULL when an allocation fails,
//   and it leaks no memory in that case.
// - stringlist_free frees the list and all the memory that
//   the list owns.
// - stringlist_new allocates with CMETAL_MALLOC. The tests
//   use CMETAL_MALLOC to make an allocation fail.
//
// The tests may crash.
//
// TODO: fix stringlist_new and stringlist_free.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cmetal_alloc.h"

typedef struct {
    char **items;
    int count;
    int capacity;
} StringList;

// my_strdup returns a copy of s in a new buffer. It returns
// NULL if the allocation fails.
char *my_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    if (copy) {
        memcpy(copy, s, len);
    }
    return copy;
}

// stringlist_new creates an empty list with room for
// capacity strings. It returns NULL if an allocation fails.
StringList *stringlist_new(int capacity) {
    StringList *list = CMETAL_MALLOC(sizeof(StringList));
    list->items =
        CMETAL_MALLOC(sizeof(char *) * (size_t)capacity);
    list->count = 0;
    list->capacity = capacity;
    return list;
}

// stringlist_add appends a copy of str to list. It does not
// check its allocations: this exercise does not cover a
// failed allocation in stringlist_add.
void stringlist_add(StringList *list, const char *str) {
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        list->items = realloc(list->items,
            sizeof(char *) * (size_t)list->capacity);
    }
    list->items[list->count] = my_strdup(str);
    list->count++;
}

// stringlist_print prints the strings of list, one per line.
void stringlist_print(const StringList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("  [%d] %s\n", i, list->items[i]);
    }
}

// stringlist_free frees list and all the memory that list
// owns.
void stringlist_free(StringList *list) {
    free(list->items);
    free(list);
}

int main(void) {
    StringList *list = stringlist_new(2);
    stringlist_add(list, "hello");
    stringlist_add(list, "advanced");
    stringlist_add(list, "C");

    stringlist_print(list);
    stringlist_free(list);

    return 0;
}
