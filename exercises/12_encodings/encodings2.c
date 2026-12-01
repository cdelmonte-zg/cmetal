// encodings2.c - Variable-length integers
//
// A varint stores an integer in 1 to 5 bytes. Each byte
// holds 7 bits of the value, starting with the lowest 7
// bits. The high bit of a byte is 1 when another byte
// follows. This format is called LEB128. A small number
// takes one byte. File formats and network protocols use
// varints for lengths, offsets and other small numbers.
//
// varint_encode writes a uint32_t as a varint. varint_decode
// reads a varint from the len bytes at in.
//
// The contract of varint_decode:
// - The function stores the value in *out and returns the
//   number of bytes that it read, from 1 to 5.
// - The function returns 0 when the input ends before the
//   varint does, when the varint has more than 5 bytes, or
//   when the value does not fit in 32 bits.
// - The function does not change *out when it returns 0.
// - The function never reads past in[len - 1].
//
// varint_encode is correct.
//
// main may appear to work. Some tests may fail.
//
// TODO: fix varint_decode.

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// varint_encode writes value into out as a varint. It
// returns the number of bytes that it wrote, from 1 to 5.
size_t varint_encode(uint32_t value, uint8_t out[5]) {
    size_t i = 0;
    while (value >= 0x80) {
        out[i++] = (uint8_t)(value | 0x80);
        value >>= 7;
    }
    out[i++] = (uint8_t)value;
    return i;
}

// The contract of varint_decode is at the top of the file.
size_t varint_decode(const uint8_t *in, size_t len,
                     uint32_t *out) {
    uint32_t result = 0;
    unsigned shift = 0;
    size_t i = 0;
    (void)len;
    for (;;) {
        uint8_t byte = in[i];
        result |= (uint32_t)(byte & 0x7F) << shift;
        i++;
        if (!(byte & 0x80)) {
            break;
        }
        shift += 7;
    }
    *out = result;
    return i;
}

int main(void) {
    uint8_t buf[5];
    uint32_t v = 0;

    size_t n = varint_encode(300, buf);
    size_t m = varint_decode(buf, n, &v);
    printf("300 -> %zu byte(s) -> %u (consumed %zu)\n", n, v,
           m);

    // varint_decode must reject a truncated varint. The buffer
    // is on the heap and has exactly 2 bytes, so the sanitizer
    // can see a read past its end.
    uint8_t *truncated = malloc(2);
    if (!truncated) return 1;
    truncated[0] = 0x80;
    truncated[1] = 0x80;  // The high bit asks for another byte.
    if (varint_decode(truncated, 2, &v) == 0) {
        printf("truncated input: rejected\n");
    } else {
        printf("truncated input: accepted\n");
    }
    free(truncated);

    return 0;
}
