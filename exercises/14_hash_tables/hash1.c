// hash1.c - Hash functions
//
// fnv1a computes the 32-bit FNV-1a hash of a string. The
// hash starts from the constant FNV_OFFSET. For each byte of
// the string, the algorithm combines the hash with the byte
// by exclusive or, and then multiplies the hash by
// FNV_PRIME. The result must be the same on every platform.
//
// Programs use hash functions for cache keys, content
// fingerprints, duplicate detection and hash tables.
//
// Two tests fail.
//
// TODO: fix fnv1a.

#include <stdio.h>
#include <stdint.h>

#define FNV_OFFSET 2166136261u
#define FNV_PRIME 16777619u

// fnv1a returns the 32-bit FNV-1a hash of the string s.
uint32_t fnv1a(const char *s) {
    uint32_t hash = FNV_OFFSET;
    for (const char *p = s; *p != '\0'; p++) {
        hash *= FNV_PRIME;
        hash ^= (uint32_t)*p;
    }
    return hash;
}

int main(void) {
    const char *samples[] = {"", "a", "foobar", "hello",
                             "caf\xE8"};
    for (int i = 0; i < 5; i++) {
        printf("fnv1a(\"%s\") = 0x%08X\n", samples[i],
               fnv1a(samples[i]));
    }
    return 0;
}
