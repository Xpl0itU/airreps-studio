/*
 * leaf_cmp_it_mov_bx__0820e5f0 — S865 stock function at 0x0820e5f0.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Clamps x to at most 0xf.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_mov_bx__0820e5f0(uint32_t x, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (x >= 0xf) {
        x = 0xf;
    }
    return x;
}
