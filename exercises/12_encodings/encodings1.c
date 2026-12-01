// encodings1.c - Byte order
//
// write_u32_le stores a uint32_t in four bytes, least
// significant byte first. This order is called
// little-endian. read_u32_le reads the value back.
//
// Binary file formats and network protocols fix the order
// of the bytes of every integer in this way.
//
// The contract of both functions:
// - The bytes in the buffer are in little-endian order on
//   every machine, whatever the byte order of the CPU is.
// - buf can point to any address, including an address that
//   is not a multiple of 4.
//
// main and the tests may appear to work. The sanitizer step
// fails.
//
// TODO: fix write_u32_le and read_u32_le.

#include <stdio.h>
#include <stdint.h>

// write_u32_le stores value in buf[0] to buf[3], least
// significant byte first, whatever the byte order of the CPU
// is. buf can point to an address that is not a multiple of
// 4.
void write_u32_le(uint8_t *buf, uint32_t value) {
    *(uint32_t *)buf = value;
}

// read_u32_le returns the value that write_u32_le stored in
// buf[0] to buf[3]. buf can point to an address that is not
// a multiple of 4.
uint32_t read_u32_le(const uint8_t *buf) {
    return (uint32_t)(buf[0] | (buf[1] << 8) | (buf[2] << 16) |
                      (buf[3] << 24));
}

int main(void) {
    uint8_t frame[16] = {0};

    // frame is aligned for a uint32_t.
    write_u32_le(frame, 0x12345678u);
    printf("aligned:    %08X\n", read_u32_le(frame));

    // frame + 1 is not aligned for a uint32_t. A file format
    // can put an integer at any offset.
    write_u32_le(frame + 1, 0xDEADBEEFu);
    printf("unaligned:  %08X\n", read_u32_le(frame + 1));

    return 0;
}
