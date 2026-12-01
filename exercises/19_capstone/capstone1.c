// capstone1.c - Writing a binary format
//
// A Chunk is a small program: an array of constants and an
// array of code bytes. chunk_write stores a Chunk in a
// buffer of cap bytes, in the format below.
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
// Save files, network messages and cache entries are written
// by functions of this kind.
//
// The contract of chunk_write:
// - The function writes the chunk in the format above and
//   returns the number of bytes that it wrote.
// - The function returns -1 when cap bytes cannot hold the
//   whole chunk. It never writes past buf[cap - 1].
// - The function returns -1 when const_count does not fit in
//   16 bits, or code_len does not fit in 32 bits.
//
// The check on const_count and code_len is correct.
//
// main may appear to work. Two tests fail.
//
// TODO: fix chunk_write.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    const double *consts;
    size_t const_count;
    const uint8_t *code;
    size_t code_len;
} Chunk;

// write_u16_le stores v in p[0] and p[1], least significant
// byte first.
static inline void write_u16_le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xff);
    p[1] = (uint8_t)(v >> 8);
}

// write_u32_le stores v in p[0] to p[3], least significant
// byte first.
static inline void write_u32_le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xff);
    p[1] = (uint8_t)((v >> 8) & 0xff);
    p[2] = (uint8_t)((v >> 16) & 0xff);
    p[3] = (uint8_t)((v >> 24) & 0xff);
}

// double_to_bits returns the bits of d. A memcpy between two
// objects of the same size is defined.
static inline uint64_t double_to_bits(double d) {
    uint64_t b;
    memcpy(&b, &d, sizeof b);
    return b;
}

// write_u64_le stores v in p[0] to p[7], least significant
// byte first.
static inline void write_u64_le(uint8_t *p, uint64_t v) {
    for (int i = 0; i < 8; i++) {
        p[i] = (uint8_t)(v >> (8 * i));
    }
}

#define CHUNK_MAGIC "CMBC"
#define CHUNK_VERSION 1

// The contract of chunk_write is at the top of the file.
long chunk_write(const Chunk *c, uint8_t *buf, size_t cap) {
    if (c->const_count > UINT16_MAX ||
        c->code_len > UINT32_MAX) {
        return -1;
    }
    size_t needed = 8 + c->const_count * 8 + 4;
    if (cap < needed) {
        return -1;
    }

    memcpy(buf, CHUNK_MAGIC, 4);
    write_u16_le(buf + 4, CHUNK_VERSION);
    write_u16_le(buf + 6, (uint16_t)(c->const_count * 8));

    size_t off = 8;
    for (size_t i = 0; i < c->const_count; i++) {
        write_u64_le(buf + off, double_to_bits(c->consts[i]));
        off += 8;
    }
    write_u32_le(buf + off, (uint32_t)c->code_len);
    off += 4;
    memcpy(buf + off, c->code, c->code_len);
    off += c->code_len;
    return (long)off;
}

#include <stdlib.h>

int main(void) {
    static const double consts[] = { 1.5 };
    static const uint8_t code[] = { 1, 0, 0 };
    Chunk c = { consts, 1, code, sizeof(code) };

    // The buffer has room for the header, one constant and the
    // field code_len, but not for the 3 code bytes.
    size_t cap = 8 + 1 * 8 + 4;
    uint8_t *buf = malloc(cap);
    if (!buf) {
        return 1;
    }
    long written = chunk_write(&c, buf, cap);
    printf("write into a small buffer: %ld (expected -1)\n",
           written);
    free(buf);
    return 0;
}
