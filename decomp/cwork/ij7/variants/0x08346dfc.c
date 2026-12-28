/*
 * leaf_cbz_ldrh_bx_movw__08346dfc — S865 stock function at 0x08346DFC.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns 0xffff when obj is 0, else the halfword at obj-4.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_ldrh_bx_movw__08346dfc(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return 0xffff;
    }
    return *(uint16_t *)((uint8_t *)(uintptr_t)obj - 4);
}
