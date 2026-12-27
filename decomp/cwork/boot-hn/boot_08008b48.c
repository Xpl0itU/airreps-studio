/*
 * boot_08008b48 — boot region, flash 0x08008b48, 124 bytes
 * (the census extent beyond the 36-byte body is data the
 * decode falls into; the body is the strncmp below).
 * HAND-WRITTEN candidate (Task HN): strncmp semantics —
 * compare until a mismatch, the end pointer, or a NUL;
 * every exit returns the byte difference. Tranche 1 failed
 * this only on byte-temp register allocation under the old
 * strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_08008b48"), used))
int32_t boot_08008b48(const uint8_t *a, const uint8_t *b, uint32_t n)
{
    if (n == 0)
        return 0;
    const uint8_t *end = a + n;
    for (;;) {
        uint8_t x = *a++;
        uint8_t y = *b++;
        if (x != y)
            return (int32_t)x - (int32_t)y;
        if (a == end)
            return (int32_t)x - (int32_t)y;
        if (x == 0)
            return (int32_t)x - (int32_t)y;
    }
}
