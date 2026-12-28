/*
 * leaf_subs_bic_bx__0835eab4 — S865 stock function at 0x0835EAB4.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns (value - sub) with the top nibble cleared.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_bic_bx__0835eab4(uint32_t value, uint32_t sub, uint32_t a2, uint32_t a3)
{
    uint32_t diff = value - sub;

    return diff & ~0xf0000000u;
}
