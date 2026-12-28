/*
 * leaf_subs_rsbs_adcs_bx__081e48e6 — S865 stock function at 0x081E48E6.
 *
 * Task IJ8 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ8 / adjudication-ij8.json).
 *
 * The subs/rsbs/adcs leaf chain on value: negates (value - 1), then adds (value - 1) back with the carry out of the negation; the other parameters are not read.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_rsbs_adcs_bx__081e48e6(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t decremented = value - 1u;
    uint32_t result = 0u - decremented;
    uint32_t carry = (decremented == 0u) ? 1u : 0u; /* C out of rsbs: no borrow */

    result = result + decremented + carry;
    return result;
}
