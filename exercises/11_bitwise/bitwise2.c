// bitwise2.c - Bit field extraction and packing
//
// A color is stored in one uint32_t in the format
// 0x00RRGGBB: bits 23 to 16 hold red, bits 15 to 8 hold
// green and bits 7 to 0 hold blue.
//
// pack_rgb builds a color from its three components.
// unpack_rgb extracts the three components from a color.
// extract_bits returns some of the bits of a value.
//
// unpack_rgb is correct.
//
// Six tests fail.
//
// TODO: fix pack_rgb and extract_bits.

#include <stdio.h>
#include <stdint.h>

// pack_rgb returns the color 0x00RRGGBB for the components
// r, g and b.
uint32_t pack_rgb(uint8_t r, uint8_t g, uint8_t b) {
    return ((uint32_t)r << 8) | ((uint32_t)g << 8) |
           (uint32_t)b;
}

// unpack_rgb stores the red, green and blue components of
// color in *r, *g and *b.
void unpack_rgb(uint32_t color, uint8_t *r, uint8_t *g,
                uint8_t *b) {
    *r = (color >> 16) & 0xFF;
    *g = (color >> 8) & 0xFF;
    *b = color & 0xFF;
}

// extract_bits returns count bits of value, starting at bit
// start. For example, extract_bits(0xABCD, 4, 8) is 0xBC.
//
// count must be greater than 0 and less than 32. A shift by
// 32, the full width of the type, is undefined behavior
// (C11 6.5.7p3).
uint32_t extract_bits(uint32_t value, int start, int count) {
    uint32_t mask = (1u << count);
    return (value >> start) & mask;
}

int main(void) {
    uint32_t color = pack_rgb(0xFF, 0x00, 0x80);
    printf("Packed: 0x%08X\n", color);

    uint8_t r, g, b;
    unpack_rgb(color, &r, &g, &b);
    printf("Unpacked: R=0x%02X G=0x%02X B=0x%02X\n", r, g, b);

    printf("extract_bits(0xABCD, 4, 8) = 0x%X\n",
           extract_bits(0xABCD, 4, 8));
    return 0;
}
