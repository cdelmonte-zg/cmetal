// structs1.c - Struct layout and sizeof
//
// The compiler adds padding bytes to a struct so that each
// field starts at a multiple of its alignment.
//
// record_t has three fields: a char, a double and an
// int. On the ABIs that this exercise assumes, the three
// fields fit in a struct of 16 bytes. The fields must keep
// their types, and the struct must keep the alignment of a
// double.
//
// One test fails.
//
// TODO: change record_t so that its size is 16 bytes.

#include <stdio.h>
#include <stddef.h>

// Sizes and alignments depend on the ABI, not on the C
// standard. C11 guarantees only that members are laid out in
// declaration order, with no padding before the first one.
// The numbers in this exercise assume the 64-bit ABIs that
// cmetal supports (x86-64 and AArch64 on Linux and macOS).
// The asserts below check the assumption.
_Static_assert(sizeof(int) == 4 && sizeof(double) == 8,
               "structs1 assumes 4-byte int and 8-byte double");
_Static_assert(_Alignof(double) == 8,
               "structs1 assumes 8-byte-aligned double");

// point_t is a 2D point. It has two ints and no
// padding.
typedef struct {
    int x;
    int y;
} point_t;

// record_t is a record with a flag, a value and a
// count.
typedef struct {
    char flag;
    double value;
    int count;
} record_t;

// record_size returns the size of record_t.
size_t record_size(void) {
    return sizeof(record_t);
}

// make_record returns a record_t with the given
// fields.
record_t make_record(double value, int count,
                            char flag) {
    record_t r;
    r.value = value;
    r.count = count;
    r.flag = flag;
    return r;
}

int main(void) {
    printf("sizeof(point_t)  = %zu\n",
           sizeof(point_t));
    printf("sizeof(record_t) = %zu\n",
           sizeof(record_t));

    record_t r = make_record(3.14, 42, 'A');
    printf("record: value=%.2f count=%d flag=%c\n",
           r.value, r.count, r.flag);

    return 0;
}
