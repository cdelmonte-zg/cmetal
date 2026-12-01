// const1.c - The const qualifier
//
// string_length returns the length of a string. array_max
// returns the largest element of an int array. print_person
// writes a description of a person into a buffer.
//
// The tests call the three functions with const arguments.
//
// main prints the right values. The tests do not
// compile.
//
// TODO: change the three functions so that the tests compile.

#include <stdio.h>
#include <string.h>

struct person {
    char name[64];
    int age;
};

// string_length returns the length of the string s.
size_t string_length(char *s) {
    size_t len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// array_max returns the largest element of arr. len must be
// at least 1.
int array_max(int *arr, int len) {
    int max = arr[0];
    for (int i = 1; i < len; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// print_person writes "<name> is <age> years old" into buf.
void print_person(struct person *p, char *buf,
                  size_t buf_size) {
    snprintf(buf, buf_size, "%s is %d years old", p->name,
             p->age);
}

int main(void) {
    char greeting[] = "Hello, world!";
    printf("Length of \"%s\" = %zu\n", greeting,
           string_length(greeting));

    int nums[] = {3, 7, 1, 9, 4};
    printf("Max = %d\n", array_max(nums, 5));

    struct person alice = {"Alice", 30};
    char buf[128];
    print_person(&alice, buf, sizeof(buf));
    printf("%s\n", buf);

    return 0;
}
