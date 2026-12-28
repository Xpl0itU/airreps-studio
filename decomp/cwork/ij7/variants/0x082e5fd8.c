/*
 * leaf_cbz_ldrb_lsrs_subs__082e5fd8 — S865 stock function at 0x082E5FD8.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns obj unchanged when it is 0; else returns 1 when the top two bits of the byte at src+5 equal 1, else 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_ldrb_lsrs_subs__082e5fd8(uint32_t obj, uint32_t src, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return obj;
    }
    {
        uint32_t field = *(uint8_t *)((uint8_t *)(uintptr_t)src + 5) >> 6;

        return (field == 1) ? 1u : 0u;
    }
}
