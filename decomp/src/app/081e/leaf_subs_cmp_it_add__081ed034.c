/*
 * leaf_subs_cmp_it_add__081ed034 — S865 stock function at 0x081ed034.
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

uint32_t leaf_subs_cmp_it_add__081ed034(uint32_t sub, uint32_t val, uint32_t a2, uint32_t a3)
{
    uint32_t diff = val - sub;
    if (val < sub) {
        diff += 0x07d00000u;
    }
    return diff;
}
