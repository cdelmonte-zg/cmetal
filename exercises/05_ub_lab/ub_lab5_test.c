// ub_lab5_test.c - Tests for ub_lab5.c

#include "cmetal_exercise.h"

/* dirty_heap fills a freed block of sizeof(Student) bytes
   with 0xAA. The next malloc of a Student usually returns
   that block, so the fields that student_new does not set
   are not 0. */
static void dirty_heap(void) {
    Student *p = malloc(sizeof(Student));
    if (p) {
        memset(p, 0xAA, sizeof(*p));
        free(p);
    }
}

TEST(test_create) {
    Student *s = student_new("Bob", 25);
    ASSERT(s != NULL);
    ASSERT_STR_EQ(s->name, "Bob");
    ASSERT_EQ(s->age, 25);
    student_free(s);
}

TEST(test_default_score) {
    dirty_heap();
    Student *s = student_new("Charlie", 30);
    ASSERT(s != NULL);
    /* After creation, score must be 0. */
    ASSERT_EQ(s->score, 0);
    student_free(s);
}

TEST(test_default_active) {
    dirty_heap();
    Student *s = student_new("Diana", 22);
    ASSERT(s != NULL);
    /* After creation, active must be 0. */
    ASSERT_EQ(s->active, 0);
    student_free(s);
}

TEST(test_effective_score_inactive) {
    dirty_heap();
    Student *s = student_new("Eve", 19);
    ASSERT(s != NULL);
    /* A student that is not active has effective score 0. */
    ASSERT_EQ(student_effective_score(s), 0);
    student_free(s);
}

TEST(test_effective_score_active) {
    Student *s = student_new("Frank", 21);
    ASSERT(s != NULL);
    s->active = 1;
    s->score = 95;
    ASSERT_EQ(student_effective_score(s), 95);
    student_free(s);
}

TEST(test_long_name_truncated) {
    Student *s =
        student_new("Abcdefghijklmnopqrstuvwxyz1234567890", 18);
    ASSERT(s != NULL);
    ASSERT_EQ(strlen(s->name), 31u);
    student_free(s);
}

int main(void) {
    RUN_TEST(test_create);
    RUN_TEST(test_default_score);
    RUN_TEST(test_default_active);
    RUN_TEST(test_effective_score_inactive);
    RUN_TEST(test_effective_score_active);
    RUN_TEST(test_long_name_truncated);
    TEST_REPORT();
}
