// hash1_test.c - Tests for hash1.c

#include "cmetal_exercise.h"

TEST(test_published_vectors) {
    /* These values are the published FNV-1a test vectors. */
    ASSERT_EQ(fnv1a(""), 0x811C9DC5u);
    ASSERT_EQ(fnv1a("a"), 0xE40C292Cu);
    ASSERT_EQ(fnv1a("foobar"), 0xBF9CF968u);
    ASSERT_EQ(fnv1a("hello"), 0x4F9F2CABu);
}

TEST(test_high_bit_bytes) {
    /* The string contains the byte 0xE8. The hash works on
     * bytes, so the text encoding does not matter. */
    ASSERT_EQ(fnv1a("caf\xE8"), 0x3408C00Fu);
}

TEST(test_different_strings_differ) {
    ASSERT_NE(fnv1a("port"), fnv1a("path"));
    ASSERT_NE(fnv1a("aa"), fnv1a("ab"));
}

int main(void) {
    RUN_TEST(test_published_vectors);
    RUN_TEST(test_high_bit_bytes);
    RUN_TEST(test_different_strings_differ);
    TEST_REPORT();
}
