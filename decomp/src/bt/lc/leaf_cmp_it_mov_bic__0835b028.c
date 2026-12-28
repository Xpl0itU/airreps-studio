/*
 * leaf_cmp_it_mov_bic__0835b028 — S865 stock function at 0x0835B028.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Clamps value to limit (signed), floors at 0, and returns the low byte.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_mov_bic__0835b028(uint32_t value, uint32_t limit, uint32_t a2, uint32_t a3)
{
    uint32_t result = value;

    if ((int32_t)result >= (int32_t)limit) {
        result = limit;
    }
    if ((int32_t)result < 0) {
        result = 0;
    }
    return result & 0xffu;
}
