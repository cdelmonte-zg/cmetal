// tagged1_test.c - Tests for tagged1.c

#include "cmetal_exercise.h"

TEST(test_accessors_reject_other_types) {
    ConfigValue b = config_bool(true);
    double d = 99.5;
    ASSERT_EQ(config_as_number(&b, &d), -1);
    ASSERT(d == 99.5); /* d is unchanged */

    ConfigValue n = config_number(3.5);
    bool flag = true;
    ASSERT_EQ(config_as_bool(&n, &flag), -1);
    ASSERT(flag == true); /* flag is unchanged */
    ASSERT(config_as_string(&n) == NULL);
}

TEST(test_accessors_return_the_value) {
    ConfigValue n = config_number(2.5);
    double d = 0;
    ASSERT_EQ(config_as_number(&n, &d), 0);
    ASSERT(d == 2.5);

    ConfigValue b = config_bool(false);
    bool flag = true;
    ASSERT_EQ(config_as_bool(&b, &flag), 0);
    ASSERT(flag == false);
}

TEST(test_equal_strings_by_content) {
    ConfigValue a = config_string("hello");
    ConfigValue b = config_string("hello");
    ConfigValue c = config_string("world");
    /* a and b hold the same text in two buffers. */
    ASSERT(config_equal(&a, &b));
    ASSERT(!config_equal(&a, &c));
    config_free(&a);
    config_free(&b);
    config_free(&c);
}

TEST(test_equal_mixed_types) {
    ConfigValue n = config_number(1.0);
    ConfigValue b = config_bool(true);
    ConfigValue nil = config_null();
    ASSERT(!config_equal(&n, &b));
    ASSERT(!config_equal(&b, &nil));
    ASSERT(config_equal(&nil, &nil));
}

TEST(test_free_resets_to_null) {
    ConfigValue s = config_string("gone");
    config_free(&s);
    ASSERT_EQ(s.type, CFG_NULL);
    /* config_free of a CFG_NULL value must do nothing. */
    config_free(&s);
    ASSERT_EQ(s.type, CFG_NULL);
}

int main(void) {
    RUN_TEST(test_accessors_reject_other_types);
    RUN_TEST(test_accessors_return_the_value);
    RUN_TEST(test_equal_strings_by_content);
    RUN_TEST(test_equal_mixed_types);
    RUN_TEST(test_free_resets_to_null);
    TEST_REPORT();
}
