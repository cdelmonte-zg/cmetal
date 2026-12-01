// bytecode3_test.c - Tests for bytecode3.c

#include "cmetal_exercise.h"

TEST(test_add_then_halt) {
    /* The program computes 2 + 3. */
    static const uint8_t code[] = {
        OP_CONST, 0, OP_CONST, 1, OP_ADD, OP_HALT
    };
    static const double consts[] = { 2.0, 3.0 };
    Chunk chunk = { code, sizeof(code), consts, 2 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), RUN_OK);
    ASSERT(result == 5.0);
}

TEST(test_mul_multiplies) {
    /* The program computes 2 * 4. */
    static const uint8_t code[] = {
        OP_CONST, 0, OP_CONST, 1, OP_MUL, OP_HALT
    };
    static const double consts[] = { 2.0, 4.0 };
    Chunk chunk = { code, sizeof(code), consts, 2 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), RUN_OK);
    ASSERT(result == 8.0);
}

TEST(test_neg_negates) {
    static const uint8_t code[] = {
        OP_CONST, 0, OP_NEG, OP_HALT
    };
    static const double consts[] = { 5.0 };
    Chunk chunk = { code, sizeof(code), consts, 1 };
    double result = 0.0;
    ASSERT_EQ(run(&chunk, &result), RUN_OK);
    ASSERT(result == -5.0);
}

TEST(test_add_mul_combined) {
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

TEST(test_bad_programs_are_reported) {
    static const uint8_t truncated[] = { OP_CONST };
    static const uint8_t unknown[] = { 0x7f, OP_HALT };
    static const double consts[] = { 2.0 };
    double result = 0.0;
    Chunk t = { truncated, sizeof(truncated), consts, 1 };
    ASSERT_EQ(run(&t, &result), ERR_TRUNCATED);
    Chunk u = { unknown, sizeof(unknown), consts, 1 };
    ASSERT_EQ(run(&u, &result), ERR_BAD_OPCODE);
}

int main(void) {
    RUN_TEST(test_add_then_halt);
    RUN_TEST(test_mul_multiplies);
    RUN_TEST(test_neg_negates);
    RUN_TEST(test_add_mul_combined);
    RUN_TEST(test_bad_programs_are_reported);
    TEST_REPORT();
}
