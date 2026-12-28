/*
 * leaf_adds_uxth_bx__0829b5d8 — S865 stock function at 0x0829B5D8.
 *
 * Task IJ8 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ8 / adjudication-ij8.json).
 *
 * Returns (value + 12) truncated to 16 bits (adds/uxth leaf); the other parameters are not read.
 */
#include <stdint.h>

uint32_t leaf_adds_uxth_bx__0829b5d8(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ((value + 12) & 0xffff);
}
