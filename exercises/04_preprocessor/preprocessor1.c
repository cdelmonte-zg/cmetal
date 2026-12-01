// preprocessor1.c - Macro stringification and token pasting
//
// The preprocessor has two operators for macro arguments.
// The # operator turns an argument into a string literal.
// The ## operator joins two tokens into one.
//
// A comment above each macro says what the macro must
// expand to.
//
// The file does not compile.
//
// TODO: fix STRINGIFY, CONCAT and FORMAT_VAR.

#include <stdio.h>
#include <string.h>

// STRINGIFY(hello) must expand to the string "hello".
#define STRINGIFY(x) x

// CONCAT(foo, bar) must expand to the identifier foobar.
#define CONCAT(a, b) a b

// FORMAT_VAR(buf, size, x) writes "<name> = <value>" into
// buf, where <name> is the name of the variable. With
// int x = 42, the result is "x = 42".
#define FORMAT_VAR(buf, size, var) \
    snprintf(buf, size, "%s = %d", "var", var)

int main(void) {
    int my_value = 42;
    char buf[64];
    FORMAT_VAR(buf, sizeof buf, my_value);
    printf("%s\n", buf);

    printf("STRINGIFY test: %s\n", STRINGIFY(hello_world));

    int foobar = 99;
    printf("CONCAT test: %d\n", CONCAT(foo, bar));

    return 0;
}
