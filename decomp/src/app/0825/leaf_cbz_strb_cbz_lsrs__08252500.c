/*
 * leaf_cbz_strb_cbz_lsrs__08252500 — S865 stock function at 0x08252500.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores the low byte of value at dst_lo (when non-null); when dst_hi is non-null, shifts value right 16, stores its low byte there and returns the shifted value; else returns value.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_strb_cbz_lsrs__08252500(uint32_t value, uint32_t dst_lo, uint32_t dst_hi, uint32_t a3)
{
    uint32_t result = value;

    if (dst_lo != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_lo + 0) = (uint8_t)result;
    }
    if (dst_hi != 0) {
        result = result >> 0x10;
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_hi + 0) = (uint8_t)result;
    }
    return result;
}
