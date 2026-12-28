/*
 * leaf_cmp_b_cbz_subs__081ccebc — S865 stock function at 0x081CCEBC.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns 1 when value is 0 or 7, else 0 (values above 8 also give 0).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_b_cbz_subs__081ccebc(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value > 8) {
        return 0;
    }
    if (value == 0) {
        return 1;
    }
    return (value - 7 == 0) ? 1u : 0u;
}
