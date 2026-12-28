/*
 * leaf_cbz_movs_str_str__08239278 — S865 stock function at 0x08239278.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns -1 when guard is 0; else clears the words at dst1 and dst2 and returns 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_movs_str_str__08239278(uint32_t guard, uint32_t dst1, uint32_t dst2, uint32_t a3)
{
    if (guard == 0) {
        return 0xffffffffu;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)dst1 + 0) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)dst2 + 0) = 0;
    return 0;
}
