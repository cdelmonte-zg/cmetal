// bytecode3.c - Jump tables
//
// run executes a small program. The program is a sequence of
// bytes, chunk->code. Each instruction is one opcode byte.
// OP_CONST has one more byte: the index of a constant in
// chunk->consts. The instructions work on a stack of doubles.
// OP_HALT ends the program, and the value on top of the stack
// is the result.
//
// This version of run has no switch statement. It uses a
// table of label addresses and jumps with goto. This
// technique is called computed goto. It is a GNU C extension
// that gcc and clang accept, and cmetal compiles this file
// with -std=gnu11.
//
// The syntax of computed goto:
//   &&label        is the address of a label.
//   goto *address  jumps to an address.
// The table is indexed by the opcode: entry i is the address
// of the code for opcode i. The macro DISPATCH reads the next
// opcode, checks it and jumps to its entry in the table.
// There is no loop: after a block of code, execution
// continues with the code that follows it in the file.
//
// Message handlers, state machines and device drivers use
// tables of functions or labels that are indexed by an enum.
//
// The contract of run: the function stores the result in
// *result and returns RUN_OK for a valid program. It returns
// an ERR_ value for a program that is not valid.
//
// The checks on the code, the constants, the opcodes and the
// stack are correct.
//
// Four tests fail.
//
// TODO: fix run.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

// The opcodes:
//   OP_HALT   stops the program. The top of the stack is the
//             result.
//   OP_CONST  pushes consts[i], where i is the next byte.
//   OP_ADD    pops b, pops a and pushes a + b.
//   OP_MUL    pops b, pops a and pushes a * b.
//   OP_NEG    pops a and pushes -a.
enum {
    OP_HALT = 0,
    OP_CONST = 1,
    OP_ADD = 2,
    OP_MUL = 3,
    OP_NEG = 4,
    OP_COUNT
};

typedef struct {
    const uint8_t *code;
    size_t code_len;
    const double *consts;
    size_t const_count;
} Chunk;

// The values that run returns:
//   RUN_OK          The program ended with OP_HALT.
//   ERR_TRUNCATED   The code ends inside an instruction.
//   ERR_BAD_CONST   An index is outside the constants.
//   ERR_BAD_OPCODE  A byte is not an opcode.
//   ERR_NO_HALT     The code ends without OP_HALT.
//   ERR_STACK       An instruction needs a value from an empty
//                   stack, or room in a full stack.
#define RUN_OK          0
#define ERR_TRUNCATED  -1
#define ERR_BAD_CONST  -2
#define ERR_BAD_OPCODE -3
#define ERR_NO_HALT    -4
#define ERR_STACK      -5

#define STACK_MAX 16

// The contract of run is at the top of the file.
int run(const Chunk *chunk, double *result) {
    // dispatch_table holds one label address for each opcode.
    // Entry i is the address of the code for opcode i.
    static const void *dispatch_table[OP_COUNT] = {
        &&do_halt, &&do_const, &&do_add, &&do_neg, &&do_mul
    };

    double stack[STACK_MAX];
    size_t sp = 0;
    size_t pc = 0;

    // DISPATCH reads the next opcode, checks it and jumps to
    // its entry in the table.
#define DISPATCH()                                \
    do {                                          \
        if (pc >= chunk->code_len) {              \
            return ERR_NO_HALT;                   \
        }                                         \
        uint8_t op = chunk->code[pc++];           \
        if (op >= OP_COUNT) {                     \
            return ERR_BAD_OPCODE;                \
        }                                         \
        goto *dispatch_table[op];                 \
    } while (0)

    DISPATCH();

do_halt:
    if (sp == 0) {
        return ERR_STACK;
    }
    *result = stack[sp - 1];
    return RUN_OK;

do_const: {
    if (pc >= chunk->code_len) {
        return ERR_TRUNCATED;
    }
    uint8_t idx = chunk->code[pc++];
    if (idx >= chunk->const_count) {
        return ERR_BAD_CONST;
    }
    if (sp == STACK_MAX) {
        return ERR_STACK;
    }
    stack[sp++] = chunk->consts[idx];
    DISPATCH();
}

do_add: {
    if (sp < 2) {
        return ERR_STACK;
    }
    double b = stack[--sp];
    double a = stack[--sp];
    stack[sp++] = a + b;
}

do_mul: {
    if (sp < 2) {
        return ERR_STACK;
    }
    double b = stack[--sp];
    double a = stack[--sp];
    stack[sp++] = a * b;
    DISPATCH();
}

do_neg:
    if (sp < 1) {
        return ERR_STACK;
    }
    stack[sp - 1] = -stack[sp - 1];
    DISPATCH();

#undef DISPATCH
}

int main(void) {
    /* The program computes (2 + 3) * 4. */
    static const uint8_t code[] = {
        OP_CONST, 0, OP_CONST, 1, OP_ADD,
        OP_CONST, 2, OP_MUL, OP_HALT
    };
    static const double consts[] = { 2.0, 3.0, 4.0 };
    Chunk chunk = { code, sizeof(code), consts, 3 };
    double result = 0.0;
    int rc = run(&chunk, &result);
    printf("(2 + 3) * 4: rc=%d result=%g\n", rc, result);
    printf("expected:    rc=0 result=20\n");
    return 0;
}
