// encodings3.c - Bit packing
//
// pack_bits stores count values of width bits each, one
// after the other, without gaps. The first value takes the
// lowest bits of the first byte. unpack_bits reads the
// values back. With a width of 5 bits, 8 values take 5
// bytes. Columnar file formats and compressed indexes store
// integers in this way.
//
// The contract of both functions:
// - width is from 1 to 32, and every value fits in width
//   bits.
// - Each function returns the number of bytes that it wrote
//   or read. That number is (count * width + 7) / 8.
// - unpack_bits returns the values that pack_bits stored,
//   for every width from 1 to 32.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix pack_bits and unpack_bits.

#include <stdio.h>
#include <stdint.h>

// pack_bits packs count values of width bits each into out.
// The first value takes the lowest bits of out[0]. The
// function returns the number of bytes that it wrote.
size_t pack_bits(const uint32_t *values, size_t count,
                 unsigned width, uint8_t *out) {
    uint32_t mask = (1u << width) - 1;
    uint64_t acc = 0;
    unsigned nbits = 0;
    size_t n = 0;
    for (size_t i = 0; i < count; i++) {
        acc |= (uint64_t)(values[i] & mask) << nbits;
        nbits += width;
        while (nbits >= 8) {
            out[n++] = (uint8_t)(acc & 0xFF);
            acc >>= 8;
            nbits -= 8;
        }
    }
    return n;
}

// unpack_bits reads count values of width bits each from in
// and stores them in values. The function returns the number
// of bytes that it read.
size_t unpack_bits(const uint8_t *in, size_t count,
                   unsigned width, uint32_t *values) {
    uint32_t mask = (1u << width) - 1;
    uint64_t acc = 0;
    unsigned nbits = 0;
    size_t n = 0;
    for (size_t i = 0; i < count; i++) {
        while (nbits < width) {
            acc |= (uint64_t)in[n++] << nbits;
            nbits += 8;
        }
        values[i] = (uint32_t)(acc & mask);
        acc >>= width;
        nbits -= width;
    }
    return n;
}

int main(void) {
    // With a width of 5 bits, 8 values take 5 bytes.
    const uint32_t small[8] = {3, 7, 31, 0, 15, 1, 22, 9};
    uint8_t buf[64];
    uint32_t back[8] = {0};
    size_t n = pack_bits(small, 8, 5, buf);
    printf("8 values @ 5 bits -> %zu bytes\n", n);
    unpack_bits(buf, 8, 5, back);
    printf("roundtrip: %u %u %u ... %u\n", back[0], back[1],
           back[2], back[7]);

    // 32 is a valid width: the values keep all their 32 bits.
    const uint32_t wide[2] = {0xDEADBEEFu, UINT32_MAX};
    uint32_t wide_back[2] = {0};
    n = pack_bits(wide, 2, 32, buf);
    unpack_bits(buf, 2, 32, wide_back);
    printf("width 32: %zu bytes, %08X %08X\n", n, wide_back[0],
           wide_back[1]);

    return 0;
}
