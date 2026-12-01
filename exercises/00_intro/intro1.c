// intro1.c - First exercise
//
// This exercise shows how cmetal works. The program compiles
// and prints a message, but it exits with status 1.
//
// In C, main returns 0 for success. Any other value means
// failure. cmetal accepts an exercise when the program
// exits with status 0.
//
// The other exercises also have tests, and some of them run
// with the sanitizers. cmetal accepts an exercise when every
// step passes.
//
// TODO: change the return value of main to 0.

#include <stdio.h>

int main(void) {
    printf("Welcome to cmetal! Let's learn some advanced C.\n");

    return 1;
}
