// const3_test.c - Tests for const3.c

#include "cmetal_exercise.h"

/* dirty_heap fills a freed block of sizeof(struct config)
 * bytes with 0xAA. The next malloc of a struct config
 * usually returns that block, so a title without a
 * terminator does not end by chance. */
static void dirty_heap(void) {
    struct config *p = malloc(sizeof(*p));
    if (p) {
        memset(p, 0xAA, sizeof(*p));
        free(p);
    }
}

TEST(test_config_create) {
    struct config *c = config_create(800, 600, "Test");
    ASSERT(c != NULL);
    ASSERT_EQ(config_width(c), 800);
    ASSERT_EQ(config_height(c), 600);
    config_destroy(c);
}

TEST(test_config_title_copied) {
    char title[32];
    snprintf(title, sizeof(title), "Dynamic");
    struct config *c = config_create(100, 200, title);
    /* The config has its own copy of the title. */
    title[0] = 'X';
    char buf[128];
    config_describe(c, buf, sizeof(buf));
    ASSERT_STR_EQ(buf, "Dynamic: 100x200");
    config_destroy(c);
}

TEST(test_config_describe_format) {
    struct config *c = config_create(1920, 1080, "Main");
    char buf[128];
    config_describe(c, buf, sizeof(buf));
    ASSERT_STR_EQ(buf, "Main: 1920x1080");
    config_destroy(c);
}

TEST(test_config_describe_does_not_modify) {
    struct config *c = config_create(640, 480, "Window");
    char buf[128];
    config_describe(c, buf, sizeof(buf));
    /* config_describe did not change the config. */
    ASSERT_EQ(config_width(c), 640);
    ASSERT_EQ(config_height(c), 480);
    config_destroy(c);
}

TEST(test_describe_accepts_const_config) {
    /* config_describe must accept a pointer to a const
     * config. */
    struct config *c = config_create(10, 20, "RO");
    const struct config *view = c;
    char buf[128];
    config_describe(view, buf, sizeof(buf));
    ASSERT_STR_EQ(buf, "RO: 10x20");
    config_destroy(c);
}

TEST(test_config_long_title_truncated) {
    /* The title buffer has 64 bytes. A title of 199
     * characters is cut to 63 characters and a terminator. */
    char long_title[200];
    memset(long_title, 'T', sizeof(long_title) - 1);
    long_title[sizeof(long_title) - 1] = '\0';
    dirty_heap();
    struct config *c = config_create(1, 2, long_title);
    ASSERT(c != NULL);
    char buf[300];
    config_describe(c, buf, sizeof(buf));
    ASSERT_EQ(strlen(buf), 63u + strlen(": 1x2"));
    config_destroy(c);
}

TEST(test_config_small_buffer) {
    struct config *c = config_create(1920, 1080, "Main");
    char buf[8];
    config_describe(c, buf, sizeof(buf));
    /* The description is truncated to fit buf. */
    ASSERT(strlen(buf) == 7);
    config_destroy(c);
}

int main(void) {
    RUN_TEST(test_config_create);
    RUN_TEST(test_config_title_copied);
    RUN_TEST(test_config_describe_format);
    RUN_TEST(test_config_describe_does_not_modify);
    RUN_TEST(test_describe_accepts_const_config);
    RUN_TEST(test_config_long_title_truncated);
    RUN_TEST(test_config_small_buffer);
    TEST_REPORT();
}
