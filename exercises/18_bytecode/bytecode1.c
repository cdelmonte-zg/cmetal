// bytecode1.c - Decoding an instruction stream
//
// run executes a small program. The program is a sequence of
// bytes, chunk->code. Each instruction is one opcode byte.
// OP_CONST has one more byte: the index of a constant in
// chunk->consts. The instructions work on a stack of doubles.
// OP_HALT ends the program, and the value on top of the stack
// is the result.
//
// Network protocol handlers, file format decoders and job
// queues process a stream of commands in the same way. The
// stream is input: it can be damaged or incomplete.
//
// The contract of run:
// - The function stores the result in *result and returns
//   RUN_OK for a valid program.
// - The function returns an ERR_ value for a program that is
//   not valid. The comment above the ERR_ values says when
//   the function returns each of them.
// - The function never reads outside the code and the
//   constants.
//
// The checks on the stack and on the end of the code are
// correct.
//
// main may appear to work. Some tests may fail.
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
            uint8_t idx = chunk->code[pc++];
            if (sp == STACK_MAX) {
                return ERR_STACK;
            }
            stack[sp++] = chunk->consts[idx];
            break;
        }
        case OP_ADD: {
            if (sp < 2) {
                return ERR_STACK;
            }
            double b = stack[--sp];
            double a = stack[--sp];
            stack[sp++] = a + b;
            break;
        }
        case OP_MUL: {
            if (sp < 2) {
                return ERR_STACK;
            }
            double b = stack[--sp];
            double a = stack[--sp];
            stack[sp++] = a * b;
            break;
        }
        case OP_NEG:
            if (sp < 1) {
                return ERR_STACK;
            }
            stack[sp - 1] = -stack[sp - 1];
            break;
        default:
            break;
        }
    }
    return ERR_NO_HALT;
}

#include <stdlib.h>
#include <string.h>

int main(void) {
    // The program is one byte: OP_CONST without its index. The
    // code is in a heap buffer of exactly that size.
    static const uint8_t prog[] = { OP_CONST };
    uint8_t *code = malloc(sizeof(prog));
    if (!code) {
        return 1;
    }
    memcpy(code, prog, sizeof(prog));

    static const double consts[] = { 2.0 };
    Chunk chunk = { code, sizeof(prog), consts, 1 };
    double result = 0.0;
    int rc = run(&chunk, &result);
    printf("truncated program: rc=%d (expected %d)\n", rc,
           ERR_TRUNCATED);

    free(code);
    return 0;
}
