// bytecode2_test.c - Tests for bytecode2.c

#include "cmetal_exercise.h"

TEST(test_well_formed_program_runs) {
    /* The program computes (2 + 3) * 4. */
    static const uint8_t code[] = {
        OP_CONST, 0, OP_CONST, 1, OP_ADD,
        OP_CONST, 2, OP_MUL, OP_HALT
    };
    static const double consts[] = { 2.0, 3.0, 4.0 };
    Chunk chunk = { code, sizeof(code), consts, 3 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), RUN_OK);
    ASSERT(result == 20.0);
}

TEST(test_pop_from_empty_stack_is_reported) {
    static const uint8_t add_on_empty[] = { OP_ADD, OP_HALT };
    static const uint8_t neg_on_empty[] = { OP_NEG, OP_HALT };
    static const double consts[] = { 1.0 };
    double result = 0.0;
    Chunk a = { add_on_empty, sizeof(add_on_empty), consts, 1 };
    ASSERT_EQ(run(&a, &result), ERR_STACK);
    Chunk n = { neg_on_empty, sizeof(neg_on_empty), consts, 1 };
    ASSERT_EQ(run(&n, &result), ERR_STACK);
}

TEST(test_second_operand_is_missing) {
    /* OP_ADD and OP_MUL need two values. These programs
     * push one value, or none. */
    static const uint8_t add_one[] = {
        OP_CONST, 0, OP_ADD, OP_HALT
    };
    static const uint8_t mul_one[] = {
        OP_CONST, 0, OP_MUL, OP_HALT
    };
    static const uint8_t mul_none[] = { OP_MUL, OP_HALT };
    static const double consts[] = { 1.0 };
    double result = 0.0;
    Chunk a = { add_one, sizeof(add_one), consts, 1 };
    ASSERT_EQ(run(&a, &result), ERR_STACK);
    Chunk m = { mul_one, sizeof(mul_one), consts, 1 };
    ASSERT_EQ(run(&m, &result), ERR_STACK);
    Chunk e = { mul_none, sizeof(mul_none), consts, 1 };
    ASSERT_EQ(run(&e, &result), ERR_STACK);
}

TEST(test_full_stack_is_legal) {
    /* The program pushes exactly STACK_MAX values. It is
     * valid. */
    uint8_t code[STACK_MAX * 2 + 1];
    for (int i = 0; i < STACK_MAX; i++) {
        code[i * 2] = OP_CONST;
        code[i * 2 + 1] = 0;
    }
    code[STACK_MAX * 2] = OP_HALT;
    static const double consts[] = { 7.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), RUN_OK);
    ASSERT(result == 7.0);
}

TEST(test_push_on_full_stack_is_reported) {
    /* The program pushes STACK_MAX + 1 values. */
    uint8_t code[(STACK_MAX + 1) * 2 + 1];
    for (int i = 0; i < STACK_MAX + 1; i++) {
        code[i * 2] = OP_CONST;
        code[i * 2 + 1] = 0;
    }
    code[(STACK_MAX + 1) * 2] = OP_HALT;
    static const double consts[] = { 7.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), ERR_STACK);
}

int main(void) {
    RUN_TEST(test_well_formed_program_runs);
    RUN_TEST(test_pop_from_empty_stack_is_reported);
    RUN_TEST(test_second_operand_is_missing);
    RUN_TEST(test_full_stack_is_legal);
    RUN_TEST(test_push_on_full_stack_is_reported);
    TEST_REPORT();
}
