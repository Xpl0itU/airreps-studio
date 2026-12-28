/*
 * leaf_cbz_subs_bx__081ed06a — S865 stock function at 0x081ED06A.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns value unchanged when it is 0, else value - 12.
 */
#include <stdint.h>

uint32_t leaf_cbz_subs_bx__081ed06a(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value == 0) {
        return value;
    }
    return (value - 12);
}
