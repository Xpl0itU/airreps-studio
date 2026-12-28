/*
 * leaf_subs_rsbs_adcs_bx__0826b9cc — S865 stock function at 0x0826b9cc.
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

uint32_t leaf_subs_rsbs_adcs_bx__0826b9cc(uint32_t sub, uint32_t val, uint32_t a2, uint32_t a3)
{
    uint32_t t = val - sub;
    uint32_t neg = 0u - t;
    uint32_t carry = (t == 0u) ? 1u : 0u; /* C out of rsbs: no borrow */
    return neg + t + carry;
}
