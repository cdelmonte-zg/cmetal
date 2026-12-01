// ub4.c - Storage duration
//
// make_greeting builds the string "Hello, <name>!" and
// returns it.
//
// The contract of make_greeting:
// - The caller owns the returned string and frees it with
//   free. main and the tests already do that.
// - Each call returns a separate string.
// - The name can have any length.
//
// The file does not compile.
//
// TODO: fix make_greeting.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// make_greeting returns a new string "Hello, <name>!". It
// returns NULL if the allocation fails. The caller frees the
// string.
char *make_greeting(const char *name) {
    char buf[64];
    snprintf(buf, sizeof buf, "Hello, %s!", name);
    return buf;
}

int main(void) {
    char *greeting = make_greeting("world");
    if (greeting == NULL) {
        return 1;
    }
    printf("%s\n", greeting);
    free(greeting);
    return 0;
}
