/*
 * leaf_cbz_cbz_ldrb_strb__081e68e0 — S865 stock function at 0x081e68e0.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Copies five bytes from src to dst in the original's
 * access pattern (byte, word-low-byte, halfword, byte);
 * either pointer null returns -1.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_cbz_ldrb_strb__081e68e0(uint32_t dst, uint32_t src, uint32_t a2, uint32_t a3)
{
    if (src == 0 || dst == 0) {
        return 0xffffffffu;
    }
    uint8_t *d = (uint8_t *)(uintptr_t)dst;
    uint8_t *s = (uint8_t *)(uintptr_t)src;
    d[0] = s[0];
    d[4] = (uint8_t)*(uint32_t *)(s + 0x10);
    *(uint16_t *)(d + 2) = *(uint16_t *)(s + 4);
    d[1] = s[1];
    return 0;
}
