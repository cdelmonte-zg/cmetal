/*
 * cmetal_test.h — Lightweight test framework for cmetal exercises
 *
 * Usage:
 *   #include "cmetal_test.h"
 *
 *   TEST(test_addition) {
 *       ASSERT_EQ(add(2, 3), 5);
 *       ASSERT_EQ(add(0, 0), 0);
 *   }
 *
 *   int main(void) {
 *       RUN_TEST(test_addition);
 *       TEST_REPORT();
 *   }
 */
#ifndef CMETAL_TEST_H
#define CMETAL_TEST_H

#include <stdio.h>
#include <string.h>

static int cmetal_tests_run    = 0;
static int cmetal_tests_passed = 0;
static int cmetal_tests_failed = 0;

/* Undefine TEST if it was set by -DTEST on the command line */
#ifdef TEST
#undef TEST
#endif

/* Define a test function */
#define TEST(name) static void name(void)

/* A test can arm the injectable allocator of cmetal_alloc.h and then
 * fail before the allocation happens. RUN_TEST disarms it after each
 * test, so that one failing test does not make the next one fail. */
#ifdef CMETAL_ALLOC_INJECTABLE
#define CMETAL_TEST_CLEANUP() cmetal_alloc_reset()
#else
#define CMETAL_TEST_CLEANUP() ((void)0)
#endif

/* Run a test and track results. The name is flushed before the
 * test runs: if the test crashes, the output still says which
 * test it was, also when stdout is a pipe or a file. */
#define RUN_TEST(name) do {                                         \
    cmetal_tests_run++;                                             \
    int _prev_failed = cmetal_tests_failed;                         \
    printf("  test %-40s ", #name);                                 \
    fflush(stdout);                                                 \
    name();                                                         \
    CMETAL_TEST_CLEANUP();                                          \
    if (cmetal_tests_failed == _prev_failed) {                      \
        cmetal_tests_passed++;                                      \
        printf("ok\n");                                             \
    }                                                               \
} while(0)

/* Basic assertion */
#define ASSERT(expr) do {                                           \
    if (!(expr)) {                                                  \
        printf("FAILED\n");                                         \
        printf("    assertion failed: %s\n", #expr);                \
        printf("    at %s:%d\n", __FILE__, __LINE__);               \
        cmetal_tests_failed++;                                      \
        return;                                                     \
    }                                                               \
} while(0)

/* Assert equality (integers / pointers) */
#define ASSERT_EQ(a, b) do {                                        \
    if ((a) != (b)) {                                               \
        printf("FAILED\n");                                         \
        printf("    expected: %s == %s\n", #a, #b);                 \
        printf("    at %s:%d\n", __FILE__, __LINE__);               \
        cmetal_tests_failed++;                                      \
        return;                                                     \
    }                                                               \
} while(0)

/* Assert string equality */
#define ASSERT_STR_EQ(a, b) do {                                    \
    if (strcmp((a), (b)) != 0) {                                    \
        printf("FAILED\n");                                         \
        printf("    expected: \"%s\" == \"%s\"\n", (a), (b));       \
        printf("    at %s:%d\n", __FILE__, __LINE__);               \
        cmetal_tests_failed++;                                      \
        return;                                                     \
    }                                                               \
} while(0)

/* Assert not equal */
#define ASSERT_NE(a, b) do {                                        \
    if ((a) == (b)) {                                               \
        printf("FAILED\n");                                         \
        printf("    expected: %s != %s\n", #a, #b);                 \
        printf("    at %s:%d\n", __FILE__, __LINE__);               \
        cmetal_tests_failed++;                                      \
        return;                                                     \
    }                                                               \
} while(0)

/* Print test summary and return appropriate exit code */
#define TEST_REPORT() do {                                          \
    printf("\n  %d tests, %d passed, %d failed\n",                  \
        cmetal_tests_run, cmetal_tests_passed, cmetal_tests_failed);\
    return cmetal_tests_failed > 0 ? 1 : 0;                        \
} while(0)

#endif /* CMETAL_TEST_H */
