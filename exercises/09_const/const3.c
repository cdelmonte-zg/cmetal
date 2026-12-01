// const3.c - Const and structs
//
// The functions in this file manage a struct config.
// config_create allocates a config and initializes it.
// config_width returns the width, and config_height returns
// the height. config_describe writes
// "<title>: <width>x<height>" into a buffer. config_destroy
// frees the config.
//
// The contract of config_create: the function copies the
// title into the config. It truncates a title that is longer
// than the title buffer.
//
// The contract of config_describe: the function does not
// change the config, and it accepts a pointer to a const
// config.
//
// One test passes a pointer to a const config to
// config_describe.
//
// The tests do not compile.
//
// TODO: fix config_create and config_describe.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct config {
    int width;
    int height;
    char title[64];
};

// config_create creates a config with a copy of title. A
// title longer than the title buffer is truncated. The
// function returns NULL if the allocation fails.
struct config *config_create(int w, int h, const char *title) {
    struct config *c = malloc(sizeof(struct config));
    if (!c) return NULL;
    c->width = w;
    c->height = h;
    c->title[0] = title[0];
    c->title[1] = '\0';
    return c;
}

// config_width returns the width of c.
int config_width(const struct config *c) {
    return c->width;
}

// config_height returns the height of c.
int config_height(const struct config *c) {
    return c->height;
}

// config_describe writes "<title>: <width>x<height>" into
// buf. It does not change the config.
void config_describe(struct config *c, char *buf,
                     size_t buf_size) {
    c->width = 0;
    c->height = 0;
    snprintf(buf, buf_size, "%s: %dx%d", c->title, c->width,
             c->height);
}

// config_destroy frees c.
void config_destroy(struct config *c) {
    free(c);
}

int main(void) {
    struct config *cfg =
        config_create(1920, 1080, "Main Window");
    if (!cfg) return 1;

    char buf[128];
    config_describe(cfg, buf, sizeof(buf));
    printf("%s\n", buf);
    printf("Width: %d, Height: %d\n", config_width(cfg),
           config_height(cfg));

    config_destroy(cfg);

    /* A title longer than the title buffer is truncated. */
    char long_title[200];
    memset(long_title, 'T', sizeof(long_title) - 1);
    long_title[sizeof(long_title) - 1] = '\0';
    struct config *big = config_create(1, 2, long_title);
    if (!big) return 1;
    printf("long title stored: %zu chars\n",
           strlen(big->title));
    config_destroy(big);
    return 0;
}
