/*
 * leaf_bic_rev_bx__0833a2ea — S865 stock function at 0x0833A2EA.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Clears bit 27 of value and returns the byte-reversed word.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_bic_rev_bx__0833a2ea(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t word = value & ~0x08000000u;

    /* byte reverse */
    word = ((word & 0x000000ffu) << 24) | ((word & 0x0000ff00u) << 8) |
           ((word & 0x00ff0000u) >> 8) | ((word & 0xff000000u) >> 24);
    return word;
}
