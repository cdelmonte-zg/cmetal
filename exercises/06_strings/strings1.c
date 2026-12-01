// strings1.c - Safe string concatenation
//
// safe_strcat appends src to dst. dst_size is the total size
// of the dst buffer, including the terminator.
//
// The contract of safe_strcat:
// - If src fits, the function appends src and returns 0.
// - If src does not fit, the function appends the part of
//   src that fits and returns -1.
// - The function always terminates dst, and it never writes
//   outside the buffer.
//
// main may crash. Some tests may fail.
//
// TODO: make safe_strcat follow its contract.

#include <stdio.h>
#include <string.h>

// The contract of safe_strcat is at the top of the file.
int safe_strcat(char *dst, size_t dst_size, const char *src) {
    (void)dst_size;
    strcat(dst, src);
    return 0;
}

int main(void) {
    char buf[16] = "Hello";

    printf("Before: \"%s\"\n", buf);

    int rc = safe_strcat(buf, sizeof(buf), ", world!");
    printf("After:  \"%s\" (rc=%d)\n", buf, rc);

    rc = safe_strcat(buf, sizeof(buf),
                     " This is way too long to fit.");
    printf("Trunc:  \"%s\" (rc=%d)\n", buf, rc);

    return 0;
}
