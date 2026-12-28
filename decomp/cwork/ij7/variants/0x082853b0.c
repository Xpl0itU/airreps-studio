/*
 * arith_and_r0_r0_imm0xf8__082853b0 — S865 stock function at 0x082853B0.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns value & 248.
 */
#include <stdint.h>

uint32_t arith_and_r0_r0_imm0xf8__082853b0(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value & 248);
}
