/*
 * leaf_ldr_ldr_ldr_subs__08343128 — S865 stock function at 0x08343128.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Looks up the entry at table + index*4 and stores the difference of its words at +0x20 and +0x1c at out; returns 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldr_ldr_subs__08343128(uint32_t index, uint32_t out, uint32_t a2, uint32_t table)
{
    uint32_t entry = *(uint32_t *)((uint8_t *)(uintptr_t)table + (index << 2));
    uint32_t field_a = *(uint32_t *)((uint8_t *)(uintptr_t)entry + 0x20);
    uint32_t field_b = *(uint32_t *)((uint8_t *)(uintptr_t)entry + 0x1c);

    *(uint32_t *)((uint8_t *)(uintptr_t)out + 0) = field_a - field_b;
    return 0;
}
