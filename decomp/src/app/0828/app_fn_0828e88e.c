/*
 * fn_0828e88e — S865 stock function at 0x0828E88E.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * If the halfword at src is 0, returns out unchanged; else writes a 4-byte header at out (4, 2, low nibble of the byte at src, bits 8-11 of the halfword) and returns out+4.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828e88e(uint32_t out, uint32_t src, uint32_t a2, uint32_t a3)
{
    uint32_t word = *(uint16_t *)((uint8_t *)(uintptr_t)src);

    if (word == 0) {
        return out;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)out) = (uint8_t)0x00000004u;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 1) = (uint8_t)0x00000002u;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 2) =
        (uint8_t)(*(uint8_t *)((uint8_t *)(uintptr_t)src) & 0x0000000Fu);
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 3) =
        (uint8_t)((*(uint16_t *)((uint8_t *)(uintptr_t)src) >> 8) & 0x0000000Fu);
    return (out + 0x00000004u);
}
