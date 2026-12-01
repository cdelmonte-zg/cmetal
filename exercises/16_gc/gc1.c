// gc1.c - The mark phase
//
// A Heap keeps a list of all its objects and a set of roots.
// An object can refer to up to 4 other objects. An object is
// reachable if it is a root, or if a reachable object refers
// to it. gc_collect frees every object that is not
// reachable. It works in two phases. The mark phase sets the
// marked flag of every reachable object. The sweep phase
// frees the objects that are not marked.
//
// The mark phase is a traversal of a graph. Dependency
// resolvers, link checkers and tools that look for unused
// resources use the same traversal.
//
// The contract of gc_collect:
// - After gc_collect, the heap holds every reachable object
//   and no other object.
// - The references between objects can form a cycle.
//   gc_collect returns in that case too.
//
// The sweep phase is correct.
//
// main may crash. The tests may crash.
//
// TODO: fix mark.

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

#define MAX_REFS 4
#define MAX_ROOTS 8

typedef struct Obj Obj;
struct Obj {
    Obj *next; /* the next object in the list of all objects */
    bool marked;
    Obj *refs[MAX_REFS];
    size_t ref_count;
    int id;
};

typedef struct {
    Obj *all;
    Obj *roots[MAX_ROOTS];
    size_t root_count;
    size_t live; /* the number of objects in the heap */
} Heap;

// heap_init makes h an empty heap.
void heap_init(Heap *h) {
    h->all = NULL;
    h->root_count = 0;
    h->live = 0;
}

// heap_new allocates an object and adds it to the heap. It
// returns NULL if the allocation fails.
Obj *heap_new(Heap *h, int id) {
    Obj *o = CMETAL_MALLOC(sizeof(Obj));
    if (!o) {
        return NULL;
    }
    o->marked = false;
    o->ref_count = 0;
    o->id = id;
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

// mark sets the marked flag of o and of every object that is
// reachable from o.
static void mark(Obj *o) {
    o->marked = true;
    if (o->ref_count > 0) {
        mark(o->refs[0]);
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
        free(o);
        o = next;
    }
    heap_init(h);
}

int main(void) {
    Heap h;
    heap_init(&h);

    // root refers to two objects. a and b refer to each
    // other.
    Obj *root = heap_new(&h, 1);
    Obj *left = heap_new(&h, 2);
    Obj *right = heap_new(&h, 3);
    heap_add_root(&h, root);
    obj_add_ref(root, left);
    obj_add_ref(root, right);

    Obj *a = heap_new(&h, 4);
    Obj *b = heap_new(&h, 5);
    heap_add_root(&h, a);
    obj_add_ref(a, b);
    obj_add_ref(b, a);

    gc_collect(&h);
    printf("live after collect: %zu (expected 5)\n", h.live);

    heap_destroy(&h);
    return 0;
}
