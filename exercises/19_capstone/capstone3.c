// capstone3.c - Loading a binary format
//
// chunk_load reads a chunk file from a buffer and fills a
// Chunk. The Chunk keeps its own copies of the constants and
// of the code, so the caller can free or reuse the buffer
// after the call. chunk_free releases a Chunk.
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
// Configuration loaders and message routers make the same
// choice between pointers into their input and copies of it.
//
// The contract:
// - After chunk_load returns LOAD_OK, the Chunk does not
//   depend on the buffer.
// - chunk_free frees all the memory that chunk_load
//   allocated.
// - chunk_load returns ERR_ALLOC if an allocation fails. It
//   then frees what it has already allocated, and it does
//   not change *out.
// - A file with no constants and no code is valid.
//   chunk_load returns LOAD_OK for it and allocates no
//   memory.
// - The functions allocate with CMETAL_MALLOC. The tests use
//   CMETAL_MALLOC to make an allocation fail.
//
// The checks on the file at the start of chunk_load are
// correct.
//
// main may appear to work. Two tests fail.
//
// TODO: fix chunk_load and chunk_free.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "cmetal_alloc.h"

typedef struct {
    double *consts;
    size_t const_count;
    uint8_t *code;
    size_t code_len;
} Chunk;

#define LOAD_OK          0
#define ERR_BAD_MAGIC   -1
#define ERR_BAD_VERSION -2
#define ERR_TRUNCATED   -3
#define ERR_ALLOC       -4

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

// read_u64_le returns the 64-bit integer in p[0] to p[7].
static inline uint64_t read_u64_le(const uint8_t *p) {
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) {
        v |= (uint64_t)p[i] << (8 * i);
    }
    return v;
}

// bits_to_double returns the double that has the bits b.
static inline double bits_to_double(uint64_t b) {
    double d;
    memcpy(&d, &b, sizeof d);
    return d;
}

// The contract of chunk_load is at the top of the file.
int chunk_load(const uint8_t *buf, size_t len, Chunk *out) {
    // The checks on the file.
    if (len < 8) {
        return ERR_TRUNCATED;
    }
    if (memcmp(buf, CHUNK_MAGIC, 4) != 0) {
        return ERR_BAD_MAGIC;
    }
    if (read_u16_le(buf + 4) != CHUNK_VERSION) {
        return ERR_BAD_VERSION;
    }
    uint16_t const_count = read_u16_le(buf + 6);
    size_t off = 8;
    if ((size_t)const_count > (len - off) / 8) {
        return ERR_TRUNCATED;
    }
    size_t consts_off = off;
    off += (size_t)const_count * 8;
    if (len - off < 4) {
        return ERR_TRUNCATED;
    }
    uint32_t code_len = read_u32_le(buf + off);
    off += 4;
    if ((size_t)code_len > len - off) {
        return ERR_TRUNCATED;
    }

    // The copy of the constants. malloc(0) can return NULL
    // without an error, so the function allocates only when
    // there is something to copy.
    double *consts = NULL;
    if (const_count > 0) {
        size_t bytes = (size_t)const_count * sizeof(*consts);
        consts = CMETAL_MALLOC(bytes);
        if (!consts) {
            return ERR_ALLOC;
        }
        for (size_t i = 0; i < const_count; i++) {
            const uint8_t *p = buf + consts_off + i * 8;
            consts[i] = bits_to_double(read_u64_le(p));
        }
    }

    out->consts = consts;
    out->const_count = const_count;
    out->code = (uint8_t *)(buf + off);
    out->code_len = code_len;
    return LOAD_OK;
}

// chunk_free frees the memory of c and makes c empty.
void chunk_free(Chunk *c) {
    free(c->consts);
    c->consts = NULL;
    c->const_count = 0;
    c->code = NULL;
    c->code_len = 0;
}

int main(void) {
    static const uint8_t file[] = {
        'C', 'M', 'B', 'C', 0x01, 0x00, 0x01, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x3F,
        0x03, 0x00, 0x00, 0x00,
        1, 0, 0
    };
    uint8_t *buf = malloc(sizeof(file));
    if (!buf) {
        return 1;
    }
    memcpy(buf, file, sizeof(file));

    Chunk c = { NULL, 0, NULL, 0 };
    if (chunk_load(buf, sizeof(file), &c) != LOAD_OK) {
        free(buf);
        return 1;
    }

    // main frees the buffer and then uses the chunk.
    free(buf);

    printf("code[0] after free(buf): %d (expected 1)\n",
           c.code[0]);

    chunk_free(&c);
    return 0;
}
