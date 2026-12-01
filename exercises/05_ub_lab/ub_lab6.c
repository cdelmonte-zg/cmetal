// ub_lab6.c - Undefined behavior lab 6
//
// count_char counts the occurrences of a character in a
// string. find_last_index returns the index of the last
// occurrence of a value in an int array. my_strdup returns
// a copy of a string in a new buffer.
//
// Two of the three functions have a defect.
//
// main and the tests may appear to work. The sanitizer step
// fails.
//
// TODO: find the two functions and fix them.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// count_char returns the number of times that c appears in
// str.
int count_char(const char *str, char c) {
    int len = (int)strlen(str);
    int count = 0;
    for (int i = 0; i < len; i++) {
        if (str[i] == c) {
            count++;
        }
    }
    return count;
}

// find_last_index returns the index of the last occurrence
// of value in buf, or -1 if value is not in buf. buf has size
// elements.
int find_last_index(const int *buf, int size, int value) {
    int last = -1;
    for (int i = 0; i <= size; i++) {
        if (buf[i] == value) {
            last = i;
        }
    }
    return last;
}

// my_strdup returns a copy of the string src in a new
// buffer. It returns NULL if the allocation fails.
char *my_strdup(const char *src) {
    size_t len = strlen(src);
    char *copy = malloc(len);
    if (!copy) return NULL;
    memcpy(copy, src, len + 1);
    return copy;
}

int main(void) {
    const char *msg = "hello world";
    printf("'l' appears %d times in \"%s\"\n",
           count_char(msg, 'l'), msg);

    int data[] = {10, 20, 30, 20, 40};
    int idx = find_last_index(data, 5, 20);
    printf("Last index of 20: %d\n", idx);

    char *dup = my_strdup("test");
    if (dup) {
        printf("Duplicated: %s\n", dup);
        free(dup);
    }

    return 0;
}
