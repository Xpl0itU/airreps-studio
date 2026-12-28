/*
 * leaf_mvn_sdiv_bx__082ec3ac — S865 stock function at 0x082EC3AC.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the signed quotient 0x7fffffff / divisor.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_mvn_sdiv_bx__082ec3ac(uint32_t divisor, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((int32_t)~0x80000000u / (int32_t)divisor);
}
