/*
 * leaf_cbz_strb_cbz_lsrs__08251a5c — S865 stock function at 0x08251A5C.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores the low byte of value at dst_lo (when non-null) and the second byte at dst_hi (when non-null); returns dst_lo.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_strb_cbz_lsrs__08251a5c(uint32_t dst_lo, uint32_t dst_hi, uint32_t value, uint32_t a3)
{
    if (dst_lo != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_lo + 0) = (uint8_t)value;
    }
    if (dst_hi != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_hi + 0) = (uint8_t)(value >> 8);
    }
    return dst_lo;
}
