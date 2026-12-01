// gc3.c - Finalization
//
// A Heap keeps a list of all its objects and a set of roots.
// An object can refer to up to 4 other objects. An object is
// reachable if it is a root, or if a reachable object refers
// to it. gc_collect frees every object that is not
// reachable. It works in two phases. The mark phase sets the
// marked flag of every reachable object. The sweep phase
// frees the objects that are not marked.
//
// Each object can have a name. The object owns its name: the
// name is a string allocated for that object alone.
//
// Registries, caches and connection tables hold records that
// own strings, buffers or handles in the same way.
//
// The contract of the functions:
// - When gc_collect or heap_destroy frees an object, it also
//   frees the name of the object.
// - obj_share_name gives dst the same name as src. After the
//   call, dst and src hold equal strings in two separate
//   buffers. src must have a name.
// - obj_set_name and obj_share_name return 0. They return
//   -1, and do not change the object, if the allocation
//   fails.
// - The functions allocate with CMETAL_MALLOC. The tests use
//   CMETAL_MALLOC to make an allocation fail.
//
// Two tests fail.
//
// TODO: fix obj_share_name and the sweep in gc_collect.

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

#define MAX_REFS 4
#define MAX_ROOTS 8

typedef struct Obj Obj;
struct Obj {
    Obj *next;
    bool marked;
    Obj *refs[MAX_REFS];
    size_t ref_count;
    char *name; /* owned by this object alone, or NULL */
};

typedef struct {
    Obj *all;
    Obj *roots[MAX_ROOTS];
    size_t root_count;
    size_t live;
} Heap;

// heap_init makes h an empty heap.
void heap_init(Heap *h) {
    h->all = NULL;
    h->root_count = 0;
    h->live = 0;
}

// heap_new allocates an object and adds it to the heap. It
// returns NULL if the allocation fails.
Obj *heap_new(Heap *h) {
    Obj *o = CMETAL_MALLOC(sizeof(Obj));
    if (!o) {
        return NULL;
    }
    o->marked = false;
    o->ref_count = 0;
    o->name = NULL;
    o->next = h->all;
    h->all = o;
    h->live++;
    return o;
}

// heap_add_root adds o to the roots. It returns 0, or -1 if
// the heap already has MAX_ROOTS roots.
int heap_add_root(Heap *h, Obj *o) {
    if (h->root_count == MAX_ROOTS) {
        return -1;
    }
    h->roots[h->root_count++] = o;
    return 0;
}

// heap_remove_root removes o from the roots.
void heap_remove_root(Heap *h, Obj *o) {
    for (size_t i = 0; i < h->root_count; i++) {
        if (h->roots[i] == o) {
            h->roots[i] = h->roots[--h->root_count];
            return;
        }
    }
}

// obj_add_ref adds a reference from the object from to the
// object to. It returns 0, or -1 if from already has
// MAX_REFS references.
int obj_add_ref(Obj *from, Obj *to) {
    if (from->ref_count == MAX_REFS) {
        return -1;
    }
    from->refs[from->ref_count++] = to;
    return 0;
}

// obj_set_name gives o its own copy of name and returns 0. It
// returns -1, and does not change o, if the allocation fails.
int obj_set_name(Obj *o, const char *name) {
    size_t len = strlen(name);
    char *copy = CMETAL_MALLOC(len + 1);
    if (!copy) {
        return -1;
    }
    memcpy(copy, name, len + 1);
    free(o->name);
    o->name = copy;
    return 0;
}

// The contract of obj_share_name is at the top of the file.
int obj_share_name(Obj *dst, const Obj *src) {
    free(dst->name);
    dst->name = src->name;
    return 0;
}

// mark sets the marked flag of o and of every object that is
// reachable from o.
static void mark(Obj *o) {
    if (o->marked) {
        return;
    }
    o->marked = true;
    for (size_t i = 0; i < o->ref_count; i++) {
        mark(o->refs[i]);
    }
}

// The contract of gc_collect is at the top of the file.
void gc_collect(Heap *h) {
    for (Obj *o = h->all; o; o = o->next) {
        o->marked = false;
    }
    for (size_t i = 0; i < h->root_count; i++) {
        mark(h->roots[i]);
    }
    Obj **link = &h->all;
    while (*link) {
        Obj *o = *link;
        if (!o->marked) {
            *link = o->next;
            free(o);
            h->live--;
        } else {
            link = &o->next;
        }
    }
}

// heap_destroy frees every object of the heap.
void heap_destroy(Heap *h) {
    Obj *o = h->all;
    while (o) {
        Obj *next = o->next;
        free(o->name);
        free(o);
        o = next;
    }
    heap_init(h);
}

int main(void) {
    Heap h;
    heap_init(&h);

    // The three objects have a name and no root. gc_collect
    // must free the objects and their names.
    for (int i = 0; i < 3; i++) {
        Obj *o = heap_new(&h);
        if (!o || obj_set_name(o, "temporary") != 0) {
            heap_destroy(&h);
            return 1;
        }
    }
    gc_collect(&h);
    printf("live after collect: %zu (expected 0)\n", h.live);

    heap_destroy(&h);
    return 0;
}
