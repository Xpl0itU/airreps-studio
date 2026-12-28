/*
 * leaf_subs_rsbs_adcs_bx__08281ee0 — S865 stock function at 0x08281EE0.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns 1 when left equals right, else 0 (the shipped rsbs/adcs form computes exactly this).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_rsbs_adcs_bx__08281ee0(uint32_t left, uint32_t right, uint32_t a2, uint32_t a3)
{
    return (right - left == 0) ? 1u : 0u;
}
