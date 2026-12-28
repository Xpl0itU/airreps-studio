/*
 * leaf_cbz_ldrb_bx_mov__0821338c — S865 stock function at 0x0821338C.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns -1 when obj is 0, else the byte at obj+0xe.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_ldrb_bx_mov__0821338c(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return 0xffffffffu;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xe);
}
