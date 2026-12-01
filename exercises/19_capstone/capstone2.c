// capstone2.c - Reading a binary format
//
// chunk_parse reads a chunk file from a buffer of len bytes.
// It fills a ChunkView with pointers into the buffer. The
// view does not copy the data, so it is valid only while the
// buffer is.
//
// The format of a chunk file, where n is const_count and m is
// code_len. Every integer is little-endian.
//
//   offset      size   field
//   0           4      the bytes "CMBC"
//   4           2      version, currently 1
//   6           2      const_count, the number of constants
//   8           8 * n  the constants, as the bits of a double
//   8 + 8 * n   4      code_len, the number of code bytes
//   12 + 8 * n  m      the code
//
// Image loaders, font parsers and database pages read files
// in the same way. A file is input: it can be damaged, and
// its header can declare sizes that are not true.
//
// The contract of chunk_parse:
// - The function returns PARSE_OK for a valid file.
// - The function returns ERR_BAD_MAGIC when the first four
//   bytes are not "CMBC".
// - The function returns ERR_BAD_VERSION when the version is
//   not 1.
// - The function returns ERR_TRUNCATED when the buffer is
//   shorter than the header, the constants or the code that
//   the file declares.
// - The function never reads past buf[len - 1], and the view
//   never points past it. This holds for every value of
//   const_count and code_len.
// - The function ignores the bytes after the code.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix chunk_parse.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    const uint8_t *consts; /* const_count groups of 8 bytes */
    uint16_t const_count;
    const uint8_t *code;
    uint32_t code_len;
} ChunkView;

#define PARSE_OK         0
#define ERR_BAD_MAGIC   -1
#define ERR_BAD_VERSION -2
#define ERR_TRUNCATED   -3

#define CHUNK_MAGIC "CMBC"
#define CHUNK_VERSION 1

// read_u16_le returns the 16-bit integer in p[0] and p[1].
static inline uint16_t read_u16_le(const uint8_t *p) {
    return (uint16_t)(p[0] | (p[1] << 8));
}

// read_u32_le returns the 32-bit integer in p[0] to p[3].
static inline uint32_t read_u32_le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

// The contract of chunk_parse is at the top of the file.
int chunk_parse(const uint8_t *buf, size_t len,
                ChunkView *out) {
    if (len < 8) {
        return ERR_TRUNCATED;
    }
    uint16_t const_count = read_u16_le(buf + 6);

    size_t off = 8;
    out->consts = buf + off;
    out->const_count = const_count;
    off += (size_t)const_count * 8;

    uint32_t code_len = read_u32_le(buf + off);
    off += 4;
    out->code = buf + off;
    out->code_len = code_len;
    return PARSE_OK;
}

#include <stdlib.h>

int main(void) {
    // The file declares 4 constants, and the buffer holds only
    // one. chunk_parse must return ERR_TRUNCATED.
    static const uint8_t file[] = {
        'C', 'M', 'B', 'C', 0x01, 0x00, 0x04, 0x00,
        0, 0, 0, 0, 0, 0, 0, 0
    };
    uint8_t *buf = malloc(sizeof(file));
    if (!buf) {
        return 1;
    }
    memcpy(buf, file, sizeof(file));

    ChunkView v;
    int rc = chunk_parse(buf, sizeof(file), &v);
    printf("truncated constants: rc=%d (expected %d)\n", rc,
           ERR_TRUNCATED);
    if (rc == PARSE_OK) {
        // main reads every byte that the view declares.
        unsigned sum = 0;
        size_t count = (size_t)v.const_count * 8;
        for (size_t i = 0; i < count; i++) {
            sum += v.consts[i];
        }
        printf("sum of the bytes of the constants: %u\n", sum);
    }
    free(buf);
    return 0;
}
