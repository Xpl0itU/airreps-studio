/*
 * leaf_cmp_it_add_bx__081df5c0 — S865 stock function at 0x081DF5C0.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Adds 0x80000000 to value when it is below 0x10000000; returns the result.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_add_bx__081df5c0(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value < 0x10000000u) {
        value = value + 0x80000000u;
    }
    return value;
}
