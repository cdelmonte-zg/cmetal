// bytecode1_test.c - Tests for bytecode1.c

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

TEST(test_neg_works) {
    static const uint8_t code[] = {
        OP_CONST, 0, OP_NEG, OP_HALT
    };
    static const double consts[] = { 5.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), RUN_OK);
    ASSERT(result == -5.0);
}

TEST(test_truncated_operand_is_reported) {
    /* The code ends where the index of OP_CONST should be.
     * run must return ERR_TRUNCATED, not ERR_NO_HALT. */
    static const uint8_t code[] = { OP_CONST };
    static const double consts[] = { 2.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), ERR_TRUNCATED);
}

TEST(test_bad_constant_index_is_reported) {
    static const uint8_t code[] = { OP_CONST, 200, OP_HALT };
    static const double consts[] = { 2.0, 3.0 };
    Chunk chunk = { code, sizeof(code), consts, 2 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), ERR_BAD_CONST);
}

TEST(test_first_index_after_the_constants) {
    /* The chunk has 2 constants, so index 2 is the first
     * one that is not valid. The array has 3 elements, so
     * that a wrong read stays inside it. */
    static const uint8_t code[] = { OP_CONST, 2, OP_HALT };
    static const double consts[] = { 2.0, 3.0, 4.0 };
    Chunk chunk = { code, sizeof(code), consts, 2 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), ERR_BAD_CONST);
}

TEST(test_stack_errors_are_still_reported) {
    static const uint8_t add_on_empty[] = { OP_ADD, OP_HALT };
    static const uint8_t halt_on_empty[] = { OP_HALT };
    static const double consts[] = { 1.0 };
    double result = 0.0;
    Chunk a = { add_on_empty, sizeof(add_on_empty), consts, 1 };
    ASSERT_EQ(run(&a, &result), ERR_STACK);
    Chunk h = { halt_on_empty, sizeof(halt_on_empty), consts,
                1 };
    ASSERT_EQ(run(&h, &result), ERR_STACK);
}

TEST(test_unknown_opcode_is_reported) {
    static const uint8_t code[] = { 0x7f, OP_HALT };
    static const double consts[] = { 2.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), ERR_BAD_OPCODE);
}

TEST(test_missing_halt_is_reported) {
    static const uint8_t code[] = { OP_CONST, 0 };
    static const double consts[] = { 2.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), ERR_NO_HALT);
}

int main(void) {
    RUN_TEST(test_well_formed_program_runs);
    RUN_TEST(test_neg_works);
    RUN_TEST(test_truncated_operand_is_reported);
    RUN_TEST(test_bad_constant_index_is_reported);
    RUN_TEST(test_first_index_after_the_constants);
    RUN_TEST(test_stack_errors_are_still_reported);
    RUN_TEST(test_unknown_opcode_is_reported);
    RUN_TEST(test_missing_halt_is_reported);
    TEST_REPORT();
}
