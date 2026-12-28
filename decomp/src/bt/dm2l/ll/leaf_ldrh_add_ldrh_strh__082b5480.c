/*
 * leaf_ldrh_add_ldrh_strh__082b5480 — S865 stock function at 0x082B5480.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Reads the halfword offset at base, then copies four halfword fields from base+offset to dst at reordered offsets; returns base+offset.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrh_add_ldrh_strh__082b5480(uint32_t base, uint32_t dst, uint32_t a2, uint32_t a3)
{
    uint32_t entry = base + *(uint16_t *)((uint8_t *)(uintptr_t)base + 0);

    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 6) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 5);
    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 8) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 7);
    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 2) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 1);
    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 4) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 3);
    return entry;
}
