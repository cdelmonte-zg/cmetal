// strings2.c - String tokenizer
//
// next_token extracts the next token from a string. One
// delimiter character separates the tokens.
//
// The contract of next_token:
// - *cursor points to the rest of the string. The function
//   copies the next token into buf and moves *cursor past
//   the delimiter.
// - Two delimiters in a row enclose an empty token. The
//   string "a,,b" has the tokens "a", "" and "b".
// - The function truncates a token that is longer than
//   buf_size - 1 characters. buf_size must be at least 1.
// - The function returns 1 if it found a token, even an
//   empty one. It returns 0 at the end of the string.
//
// Two tests fail.
//
// TODO: fix next_token.

#include <stdio.h>
#include <string.h>

// The contract of next_token is at the top of the file.
int next_token(const char **cursor, char delim, char *buf,
               size_t buf_size) {
    if (*cursor == NULL) {
        buf[0] = '\0';
        return 0;
    }

    const char *start = *cursor;
    const char *end = start;

    while (*end == delim) {
        end++;
    }
    start = end;

    // Find the next delimiter or end of string
    while (*end != '\0' && *end != delim) {
        end++;
    }

    // Copy token into buf
    size_t len = (size_t)(end - start);
    if (len >= buf_size) {
        len = buf_size - 1;
    }
    memcpy(buf, start, len);
    buf[len] = '\0';

    // Advance cursor past the delimiter, or signal end
    if (*end == delim) {
        *cursor = end + 1;
    } else {
        *cursor = NULL;
    }

    return 1;
}

int main(void) {
    const char *input = "hello,world,,foo";
    const char *cursor = input;
    char token[64];

    printf("Splitting \"%s\" by ',':\n", input);
    while (next_token(&cursor, ',', token, sizeof(token))) {
        printf("  token: \"%s\"\n", token);
    }

    return 0;
}
