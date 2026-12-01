// function_pointers3_test.c - Tests for function_pointers3.c

#include "cmetal_exercise.h"

TEST(test_dispatch_add) {
    struct operation ops[] = {
        {"add",      op_add},
        {"subtract", op_subtract},
        {"multiply", op_multiply},
    };
    /* name is an array, not a string literal. It has the
     * same characters as the name in ops, at a different
     * address. */
    char name[] = "add";
    int result = 0;
    int rc = dispatch(ops, 3, name, 7, 3, &result);
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(result, 10);
}

TEST(test_dispatch_subtract) {
    struct operation ops[] = {
        {"add",      op_add},
        {"subtract", op_subtract},
        {"multiply", op_multiply},
    };
    char name[] = "subtract";
    int result = 0;
    int rc = dispatch(ops, 3, name, 20, 8, &result);
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(result, 12);
}

TEST(test_dispatch_multiply) {
    struct operation ops[] = {
        {"add",      op_add},
        {"subtract", op_subtract},
        {"multiply", op_multiply},
    };
    char name[] = "multiply";
    int result = 0;
    int rc = dispatch(ops, 3, name, 6, 7, &result);
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(result, 42);
}

TEST(test_dispatch_unknown) {
    struct operation ops[] = {
        {"add",      op_add},
        {"subtract", op_subtract},
        {"multiply", op_multiply},
    };
    char name[] = "modulo";
    int result = -999;
    int rc = dispatch(ops, 3, name, 10, 3, &result);
    ASSERT_EQ(rc, -1);
    ASSERT_EQ(result, -999);  /* result is unchanged */
}

TEST(test_dispatch_names_with_a_common_start) {
    struct operation ops[] = {
        {"add",   op_add},
        {"adder", op_multiply},
    };
    char name[] = "adder";
    int result = 0;
    int rc = dispatch(ops, 2, name, 2, 3, &result);
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(result, 6);
}

TEST(test_dispatch_part_of_a_name) {
    /* A name matches only if all of it is equal. */
    struct operation ops[] = {
        {"add", op_add},
        {"subtract", op_subtract},
    };
    char shorter[] = "ad";
    char longer[] = "addx";
    int result = -99;
    ASSERT_EQ(dispatch(ops, 2, shorter, 2, 3, &result), -1);
    ASSERT_EQ(dispatch(ops, 2, longer, 2, 3, &result), -1);
    ASSERT_EQ(result, -99);
}

int main(void) {
    RUN_TEST(test_dispatch_add);
    RUN_TEST(test_dispatch_subtract);
    RUN_TEST(test_dispatch_multiply);
    RUN_TEST(test_dispatch_unknown);
    RUN_TEST(test_dispatch_names_with_a_common_start);
    RUN_TEST(test_dispatch_part_of_a_name);
    TEST_REPORT();
}
