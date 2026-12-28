/*
 * leaf_cmp_it_rsb_bx__0830547c — S865 stock function at 0x0830547C.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the absolute value of value read as a signed word.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_rsb_bx__0830547c(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)value < 0) {
        value = 0u - value;
    }
    return value;
}
