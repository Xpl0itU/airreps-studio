/*
 * leaf_ldr_ldrh_ands_itt__0827a868 — S865 stock function at 0x0827A868.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Reads the halfword reached through obj+0xc at +0x40: returns 0 unless its bit 14 is set, in which case it returns the inverted bit 15.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldrh_ands_itt__0827a868(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0xc);
    uint32_t half = *(uint16_t *)((uint8_t *)(uintptr_t)linked + 0x40);
    uint32_t result = half & 0x4000u;

    if (result != 0) {
        result = ((~half) >> 0xf) & 1u;
    }
    return result;
}
