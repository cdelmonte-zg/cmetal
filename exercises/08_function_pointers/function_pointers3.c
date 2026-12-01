// function_pointers3.c - Dispatch tables
//
// A dispatch table maps names to functions. dispatch looks
// up name in the table ops. It calls the matching function
// with a and b, and stores the value in *result.
//
// dispatch returns 0 if it finds the name. It returns -1 if
// the name is not in the table, and then *result is
// unchanged.
//
// main prints the right values. Four tests fail.
//
// TODO: fix dispatch.

#include <stdio.h>
#include <string.h>

// struct operation is one entry of a dispatch table.
struct operation {
    const char *name;
    int (*execute)(int, int);
};

static int op_add(int a, int b) {
    return a + b;
}

static int op_subtract(int a, int b) {
    return a - b;
}

static int op_multiply(int a, int b) {
    return a * b;
}

// The contract of dispatch is at the top of the file.
int dispatch(const struct operation *ops, int count,
             const char *name, int a, int b, int *result) {
    for (int i = 0; i < count; i++) {
        if (ops[i].name == name) {
            *result = ops[i].execute(a, b);
            return 0;
        }
    }
    return -1;
}

int main(void) {
    struct operation ops[] = {
        {"add",      op_add},
        {"subtract", op_subtract},
        {"multiply", op_multiply},
    };
    int num_ops = sizeof(ops) / sizeof(ops[0]);

    const char *commands[] = {"add", "multiply", "subtract",
                              "modulo"};
    int num_cmds = sizeof(commands) / sizeof(commands[0]);

    for (int i = 0; i < num_cmds; i++) {
        int result = 0;
        int rc = dispatch(ops, num_ops, commands[i], 10, 3,
                          &result);
        if (rc == 0) {
            printf("%s(10, 3) = %d\n", commands[i], result);
        } else {
            printf("%s: unknown operation\n", commands[i]);
        }
    }

    return 0;
}
