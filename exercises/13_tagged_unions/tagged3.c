// tagged3.c - Ownership in a tagged union
//
// Attr is a tagged union that holds nothing, a number or a
// text. A text value owns its copy of the string. attr_copy
// copies an Attr. attr_set_number and attr_set_text replace
// the value of an Attr.
//
// A spreadsheet cell, a property in a user interface and a
// field of a database row are values of this kind: the type
// of the value can change over time.
//
// The contract of the functions:
// - After attr_copy, *dst and *src are independent. The
//   caller can free both.
// - attr_copy returns 0. It returns -1, and does not change
//   *dst, if an allocation fails.
// - attr_set_number and attr_set_text release the memory
//   that the old value owns. attr_set_text keeps the old
//   value if the allocation fails.
// - The functions allocate with CMETAL_MALLOC. The tests use
//   CMETAL_MALLOC to make an allocation fail.
//
// main may crash. Two tests fail.
//
// TODO: fix attr_copy, attr_set_number and attr_set_text.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cmetal_alloc.h"

typedef enum {
    ATTR_NONE,
    ATTR_NUMBER,
    ATTR_TEXT,
} AttrType;

typedef struct {
    AttrType type;
    union {
        double number;
        char *text; /* The value owns this string. */
    } as;
} Attr;

// attr_none returns a value of type ATTR_NONE.
Attr attr_none(void) {
    return (Attr){.type = ATTR_NONE};
}

// attr_number returns a value that holds the number n.
Attr attr_number(double n) {
    return (Attr){.type = ATTR_NUMBER, .as.number = n};
}

// attr_text returns a value that owns a copy of s. It
// returns an ATTR_NONE value if the allocation fails.
Attr attr_text(const char *s) {
    size_t len = strlen(s);
    char *copy = CMETAL_MALLOC(len + 1);
    if (!copy) {
        return attr_none();
    }
    memcpy(copy, s, len + 1);
    return (Attr){.type = ATTR_TEXT, .as.text = copy};
}

// attr_free releases the memory that a owns and sets a to
// ATTR_NONE.
void attr_free(Attr *a) {
    if (a->type == ATTR_TEXT) {
        free(a->as.text);
    }
    *a = attr_none();
}

// The contract of attr_copy is at the top of the file.
int attr_copy(Attr *dst, const Attr *src) {
    *dst = *src;
    return 0;
}

// The contract of attr_set_number is at the top of the file.
void attr_set_number(Attr *a, double n) {
    a->type = ATTR_NUMBER;
    a->as.number = n;
}

// The contract of attr_set_text is at the top of the file.
void attr_set_text(Attr *a, const char *s) {
    size_t len = strlen(s);
    char *copy = CMETAL_MALLOC(len + 1);
    if (!copy) {
        return;
    }
    memcpy(copy, s, len + 1);
    a->type = ATTR_TEXT;
    a->as.text = copy;
}

int main(void) {
    // label and copy must be independent: main frees both.
    Attr label = attr_text("total");
    Attr copy = attr_none();
    if (attr_copy(&copy, &label) != 0) {
        return 1;
    }
    printf("copy: %s\n", copy.as.text);
    attr_free(&label);
    attr_free(&copy);

    // slot changes from a text to a number. attr_set_number
    // must release the text.
    Attr slot = attr_text("temporary");
    attr_set_number(&slot, 42.0);
    printf("slot: %g\n", slot.as.number);
    attr_free(&slot);

    return 0;
}
