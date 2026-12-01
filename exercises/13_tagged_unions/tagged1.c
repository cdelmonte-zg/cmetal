// tagged1.c - Tagged unions
//
// A tagged union is a struct with an enum and a union. The
// enum is called the tag. It says which member of the union
// holds a value. ConfigValue is a tagged union that holds
// nothing, a bool, a number or a string. A string value
// owns its copy of the string.
//
// Configuration systems, protocol fields and query
// parameters use values of this kind.
//
// The contract of the functions:
// - config_as_number and config_as_bool store the value in
//   *out and return 0. They return -1, and do not change
//   *out, when v has a different type.
// - config_equal returns true when two values have the same
//   type and the same contents.
// - config_free releases the memory that the value owns and
//   sets the value to CFG_NULL. A second config_free of the
//   same value does nothing.
//
// main may crash. The tests may crash.
//
// TODO: fix config_as_number, config_as_bool, config_equal and
// config_free.

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    CFG_NULL,
    CFG_BOOL,
    CFG_NUMBER,
    CFG_STRING,
} ConfigType;

typedef struct {
    ConfigType type;
    union {
        bool boolean;
        double number;
        char *string; /* The value owns this string. */
    } as;
} ConfigValue;

// config_null returns a value of type CFG_NULL.
ConfigValue config_null(void) {
    return (ConfigValue){.type = CFG_NULL};
}

// config_bool returns a value that holds the bool b.
ConfigValue config_bool(bool b) {
    return (ConfigValue){.type = CFG_BOOL, .as.boolean = b};
}

// config_number returns a value that holds the number n.
ConfigValue config_number(double n) {
    return (ConfigValue){.type = CFG_NUMBER, .as.number = n};
}

// config_string returns a value that owns a copy of s. It
// returns a CFG_NULL value if the allocation fails.
ConfigValue config_string(const char *s) {
    size_t len = strlen(s);
    char *copy = malloc(len + 1);
    if (!copy) {
        return config_null();
    }
    memcpy(copy, s, len + 1);
    return (ConfigValue){.type = CFG_STRING, .as.string = copy};
}

// The contract of config_as_number is at the top of the file.
int config_as_number(const ConfigValue *v, double *out) {
    *out = v->as.number;
    return 0;
}

// The contract of config_as_bool is at the top of the file.
int config_as_bool(const ConfigValue *v, bool *out) {
    *out = v->as.boolean;
    return 0;
}

// config_as_string returns the string of v. It returns NULL
// if v is not a string.
const char *config_as_string(const ConfigValue *v) {
    return v->type == CFG_STRING ? v->as.string : NULL;
}

// The contract of config_equal is at the top of the file.
bool config_equal(const ConfigValue *a, const ConfigValue *b) {
    if (a->type != b->type) {
        return false;
    }
    switch (a->type) {
    case CFG_NULL:
        return true;
    case CFG_BOOL:
        return a->as.boolean == b->as.boolean;
    case CFG_NUMBER:
        return a->as.number == b->as.number;
    case CFG_STRING:
        return a->as.string == b->as.string;
    }
    return false;
}

// The contract of config_free is at the top of the file.
void config_free(ConfigValue *v) {
    free(v->as.string);
    v->type = CFG_NULL;
}

int main(void) {
    ConfigValue name = config_string("timeout");
    ConfigValue limit = config_number(42.0);

    printf("name:  %s\n", config_as_string(&name));
    double d = 0;
    if (config_as_number(&limit, &d) == 0) {
        printf("limit: %g\n", d);
    }

    // limit holds a number and owns no memory. name owns a
    // string.
    config_free(&limit);
    config_free(&name);
    return 0;
}
