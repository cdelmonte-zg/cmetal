// structs2.c - Opaque pointer pattern (encapsulation)
//
// Stack is a stack of int stored in an array that grows when
// it is full.
//
// The file has two parts. The first part declares the type
// Stack without its fields, and the functions. Code that
// sees only this part can hold a Stack * and call the
// functions, but it cannot read the fields. This is the
// opaque pointer pattern. main is in the first part. The
// second part defines struct Stack and the functions.
//
// The contract of stack_push changes in this exercise:
//
//     int stack_push(Stack *s, int value);
//
// stack_push returns 0 on success. It returns -1 if the
// stack cannot grow, and then the stack is unchanged.
//
// stack_pop removes the top value and returns it. It returns
// -1 if the stack is empty. With this interface a caller
// cannot tell an empty stack from a stored -1. The exercise
// accepts that limit.
//
// stack_push must allocate with CMETAL_REALLOC. The tests
// use CMETAL_REALLOC to make an allocation fail.
//
// The file does not compile: main and the tests already call
// the new contract.
//
// TODO: fix stack_push and stack_pop, and the prototype of
// stack_push.

#include <stdio.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

// The public part. In a program with several files, this part
// would be the header file. Code that sees only this part
// knows the name Stack, but not its fields.
typedef struct Stack Stack;

// stack_create creates an empty stack with room for capacity
// values. It returns NULL if capacity is less than 1 or if an
// allocation fails.
Stack *stack_create(int capacity);

// The contract of stack_push is at the top of the file.
void stack_push(Stack *s, int value);

// The contract of stack_pop is at the top of the file.
int stack_pop(Stack *s);

// stack_peek returns the top value without removing it. It
// returns -1 if the stack is empty.
int stack_peek(const Stack *s);

// stack_size returns the number of values in the stack.
int stack_size(const Stack *s);

// stack_destroy frees s. s can be NULL.
void stack_destroy(Stack *s);

// main is a caller. It comes before the definition of struct
// Stack, so it cannot read or write the fields.
int main(void) {
    Stack *s = stack_create(4);
    if (stack_push(s, 10) != 0 || stack_push(s, 20) != 0 ||
        stack_push(s, 30) != 0) {
        printf("Push failed!\n");
        stack_destroy(s);
        return 1;
    }

    printf("size: %d\n", stack_size(s));
    printf("peek: %d\n", stack_peek(s));
    printf("pop:  %d\n", stack_pop(s));
    printf("pop:  %d\n", stack_pop(s));
    printf("size: %d\n", stack_size(s));

    stack_destroy(s);
    return 0;
}

// The private part. In a program with several files, this
// part would be the .c file.
struct Stack {
    int *data;
    int top;       // index of next free slot (also the count)
    int capacity;
};

Stack *stack_create(int capacity) {
    if (capacity < 1) return NULL;
    Stack *s = malloc(sizeof(Stack));
    if (!s) return NULL;
    s->data = malloc(sizeof(int) * (size_t)capacity);
    if (!s->data) {
        free(s);
        return NULL;
    }
    s->top = 0;
    s->capacity = capacity;
    return s;
}

void stack_push(Stack *s, int value) {
    if (s->top >= s->capacity) {
        s->capacity *= 2;
        s->data = CMETAL_REALLOC(s->data,
            sizeof(int) * (size_t)s->capacity);
    }
    s->data[s->top] = value;
    s->top++;
}

int stack_pop(Stack *s) {
    s->top--;
    return s->data[s->top];
}

int stack_peek(const Stack *s) {
    if (s->top == 0) return -1;
    return s->data[s->top - 1];
}

int stack_size(const Stack *s) {
    return s->top;
}

void stack_destroy(Stack *s) {
    if (!s) return;
    free(s->data);
    free(s);
}
