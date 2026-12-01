// bytecode2.c - A bounded stack
//
// run executes a small program. The program is a sequence of
// bytes, chunk->code. Each instruction is one opcode byte.
// OP_CONST has one more byte: the index of a constant in
// chunk->consts. The instructions work on a stack of doubles.
// OP_HALT ends the program, and the value on top of the stack
// is the result.
//
// The stack has room for STACK_MAX values. push adds a value
// to the stack, and pop removes one.
//
// Undo systems, iterative tree walks and calculators keep an
// explicit stack of a fixed size in the same way.
//
// The contract of run:
// - The function returns ERR_STACK when the program pops a
//   value from an empty stack.
// - The function returns ERR_STACK when the program pushes
//   more than STACK_MAX values.
// - A program that uses exactly STACK_MAX values is valid.
// - The function never reads or writes outside the stack.
//
// The checks on the code, the constants and the opcodes are
// correct.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix push and pop, and the calls of push and pop in
// run.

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

// push adds v to the stack.
static void push(double *stack, size_t *sp, double v) {
    stack[(*sp)++] = v;
}

// pop removes the top value of the stack and returns it.
static double pop(double *stack, size_t *sp) {
    return stack[--*sp];
}

// The contract of run is at the top of the file.
int run(const Chunk *chunk, double *result) {
    double stack[STACK_MAX];
    size_t sp = 0;
    size_t pc = 0;

    while (pc < chunk->code_len) {
        uint8_t op = chunk->code[pc++];
        switch (op) {
        case OP_HALT:
            if (sp == 0) {
                return ERR_STACK;
            }
            *result = stack[sp - 1];
            return RUN_OK;
        case OP_CONST: {
            if (pc >= chunk->code_len) {
                return ERR_TRUNCATED;
            }
            uint8_t idx = chunk->code[pc++];
            if (idx >= chunk->const_count) {
                return ERR_BAD_CONST;
            }
            push(stack, &sp, chunk->consts[idx]);
            break;
        }
        case OP_ADD: {
            double b = pop(stack, &sp);
            double a = pop(stack, &sp);
            push(stack, &sp, a + b);
            break;
        }
        case OP_MUL: {
            double b = pop(stack, &sp);
            double a = pop(stack, &sp);
            push(stack, &sp, a * b);
            break;
        }
        case OP_NEG:
            push(stack, &sp, -pop(stack, &sp));
            break;
        default:
            return ERR_BAD_OPCODE;
        }
    }
    return ERR_NO_HALT;
}

int main(void) {
    // The program runs OP_ADD on an empty stack.
    static const uint8_t code[] = { OP_ADD, OP_HALT };
    static const double consts[] = { 1.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    int rc = run(&chunk, &result);
    printf("pop from empty stack: rc=%d (expected %d)\n", rc,
           ERR_STACK);
    return 0;
}
