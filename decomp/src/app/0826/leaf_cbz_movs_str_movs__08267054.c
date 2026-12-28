/*
 * leaf_cbz_movs_str_movs__08267054 — S865 stock function at 0x08267054.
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

uint32_t leaf_cbz_movs_str_movs__08267054(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj != 0) {
        *(uint32_t *)(uintptr_t)obj = 2;
        return 1;
    }
    return obj;
}
