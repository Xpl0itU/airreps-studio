/*
 * leaf_ldr_subs_subs_itt__08302bc0 — S865 stock function at 0x08302BC0.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Reverse-index table lookup: slot = word at table+8 minus index minus 1, wrapped by adding the word at table+4 when negative; returns the word at table's base pointer + slot*4.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_subs_subs_itt__08302bc0(uint32_t table, uint32_t index, uint32_t a2, uint32_t a3)
{
    int32_t slot = (int32_t)(*(uint32_t *)((uint8_t *)(uintptr_t)table + 8) - index) - 1;

    if (slot < 0) {
        slot += (int32_t)*(uint32_t *)((uint8_t *)(uintptr_t)table + 4);
    }
    {
        uint32_t base = *(uint32_t *)(uintptr_t)table;

        return *(uint32_t *)((uint8_t *)(uintptr_t)base + ((uint32_t)slot << 2));
    }
}
