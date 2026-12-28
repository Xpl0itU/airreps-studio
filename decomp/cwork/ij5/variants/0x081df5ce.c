/*
 * leaf_add_cmp_it_mov__081df5ce — S865 stock function at 0x081df5ce.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_add_cmp_it_mov__081df5ce(uint32_t x, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t flipped = x + 0x80000000u;
    if (flipped < 0x20000000u) {
        x = flipped;
    }
    return x;
}
