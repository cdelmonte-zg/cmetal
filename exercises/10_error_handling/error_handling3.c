// error_handling3.c - Error messages
//
// struct error holds an error code and a message. error_set
// fills a struct error from a format string, like printf.
// error_clear resets a struct error.
//
// parse_config_line splits a line of the form "key=value".
// It copies the key into key and the value into value.
//
// The contract of error_set:
// - error_set never writes past the end of the message
//   buffer. It truncates a message that is too long.
//
// The contract of parse_config_line:
// - The function returns 0 when it stores a key and a value.
// - The function returns -1 when line is NULL, when line has
//   no '=', when the key and its terminator do not fit in
//   key_size bytes, or when the value and its terminator do
//   not fit in value_size bytes.
// - When the function returns -1, it sets a code other than
//   0 and a message in *err.
//
// main may crash. The tests may crash.
//
// TODO: fix error_set and parse_config_line.

#include <stdio.h>
#include <string.h>
#include <stdarg.h>

struct error {
    int code;
    char message[256];
};

// error_set stores code and a formatted message in *err.
// fmt and the arguments after it work as in printf.
void error_set(struct error *err, int code, const char *fmt,
               ...) {
    err->code = code;
    va_list args;
    va_start(args, fmt);
    vsprintf(err->message, fmt, args);
    va_end(args);
}

// error_clear sets the code of *err to 0 and its message to
// the empty string.
void error_clear(struct error *err) {
    err->code = 0;
    err->message[0] = '\0';
}

// parse_config_line splits line at the first '='. Its
// contract is at the top of the file.
int parse_config_line(const char *line, char *key,
                      size_t key_size, char *value,
                      size_t value_size, struct error *err) {
    error_clear(err);

    // Find the first '='.
    const char *eq = NULL;
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '=') {
            eq = &line[i];
            break;
        }
    }

    size_t key_len = (size_t)(eq - line);
    size_t val_len = strlen(eq + 1);

    (void)key_size;
    memcpy(key, line, key_len);
    key[key_len] = '\0';

    (void)value_size;
    memcpy(value, eq + 1, val_len);
    value[val_len] = '\0';

    return 0;
}

int main(void) {
    struct error err;
    char key[32], value[32];

    int rc = parse_config_line("name=alice", key, sizeof(key),
                               value, sizeof(value), &err);
    if (rc == 0) {
        printf("key=\"%s\" value=\"%s\"\n", key, value);
    } else {
        printf("Error %d: %s\n", err.code, err.message);
    }

    // The next call passes a line without '='. Remove the
    // comment marks after you fix parse_config_line.
    // rc = parse_config_line("bad line", key, sizeof(key),
    //                        value, sizeof(value), &err);
    // if (rc != 0) {
    //     printf("Error %d: %s\n", err.code, err.message);
    // }

    /* error_set must truncate a message that is too long. */
    char big[600];
    memset(big, 'x', sizeof(big) - 1);
    big[sizeof(big) - 1] = '\0';
    error_set(&err, 9, "%s", big);
    printf("long message length: %zu\n", strlen(err.message));

    return 0;
}
