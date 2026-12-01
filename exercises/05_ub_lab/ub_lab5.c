// ub_lab5.c - Undefined behavior lab 5
//
// student_new allocates a Student with a name and an age.
// The score and the active field of a new Student are 0.
// student_print and student_effective_score read all the
// fields.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix student_new.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[32];
    int age;
    int score;
    int active;
} Student;

// student_new creates a student with the given name and
// age. The score and the active field start at 0. The
// function returns NULL if the allocation fails.
Student *student_new(const char *name, int age) {
    Student *s = malloc(sizeof(Student));
    if (!s) return NULL;

    size_t len = strlen(name);
    if (len >= sizeof(s->name)) {
        len = sizeof(s->name) - 1;
    }
    memcpy(s->name, name, len);
    s->name[len] = '\0';

    s->age = age;

    return s;
}

// student_print prints all the fields of s.
void student_print(const Student *s) {
    printf("Name: %s, Age: %d, Score: %d, Active: %s\n",
           s->name, s->age, s->score,
           s->active ? "yes" : "no");
}

// student_effective_score returns the score of s if s is
// active. It returns 0 if s is not active.
int student_effective_score(const Student *s) {
    if (s->active) {
        return s->score;
    }
    return 0;
}

void student_free(Student *s) {
    free(s);
}

int main(void) {
    Student *s = student_new("Alice", 20);
    if (!s) return 1;

    student_print(s);
    printf("Effective score: %d\n", student_effective_score(s));

    student_free(s);
    return 0;
}
