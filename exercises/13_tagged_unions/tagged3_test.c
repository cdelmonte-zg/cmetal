// tagged3_test.c - Tests for tagged3.c

#include "cmetal_exercise.h"

TEST(test_copy_is_independent) {
    Attr a = attr_text("shared?");
    Attr b = attr_none();
    ASSERT_EQ(attr_copy(&b, &a), 0);
    ASSERT_EQ(b.type, ATTR_TEXT);
    ASSERT(a.as.text != b.as.text); /* two buffers */
    ASSERT_STR_EQ(b.as.text, "shared?");
    attr_free(&a);
    /* b is still valid after a is freed. */
    ASSERT_STR_EQ(b.as.text, "shared?");
    attr_free(&b);
}

TEST(test_copy_failure_leaves_dst_untouched) {
    /* A copy of a text value needs an allocation. When that
     * allocation fails, attr_copy must return -1 and must not
     * change b. */
    Attr a = attr_text("needs a buffer");
    Attr b = attr_number(7.0);
    cmetal_fail_next_alloc();
    ASSERT_EQ(attr_copy(&b, &a), -1);
    ASSERT_EQ(b.type, ATTR_NUMBER);
    ASSERT(b.as.number == 7.0);
    attr_free(&a);
}

TEST(test_copy_of_number_needs_no_allocation) {
    Attr a = attr_number(3.5);
    Attr b = attr_none();
    cmetal_fail_next_alloc();
    /* A number needs no allocation. */
    ASSERT_EQ(attr_copy(&b, &a), 0);
    cmetal_alloc_reset();
    ASSERT_EQ(b.type, ATTR_NUMBER);
    ASSERT(b.as.number == 3.5);
}

TEST(test_transitions_replace_the_value) {
    Attr slot = attr_text("old");
    attr_set_number(&slot, 1.5);
    ASSERT_EQ(slot.type, ATTR_NUMBER);
    ASSERT(slot.as.number == 1.5);
    attr_set_text(&slot, "new");
    ASSERT_EQ(slot.type, ATTR_TEXT);
    ASSERT_STR_EQ(slot.as.text, "new");
    attr_free(&slot);
}

TEST(test_set_text_keeps_old_value_on_failure) {
    Attr slot = attr_text("keep me");
    cmetal_fail_next_alloc();
    attr_set_text(&slot, "never arrives");
    ASSERT_EQ(slot.type, ATTR_TEXT);
    ASSERT_STR_EQ(slot.as.text, "keep me");
    attr_free(&slot);
}

int main(void) {
    RUN_TEST(test_copy_is_independent);
    RUN_TEST(test_copy_failure_leaves_dst_untouched);
    RUN_TEST(test_copy_of_number_needs_no_allocation);
    RUN_TEST(test_transitions_replace_the_value);
    RUN_TEST(test_set_text_keeps_old_value_on_failure);
    TEST_REPORT();
}
