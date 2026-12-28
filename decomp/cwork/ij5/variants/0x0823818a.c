/*
 * leaf_ldr_cbz_str_movs__0823818a — S865 stock function at 0x0823818a.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Copies the word at src to both dst1 and dst2; when that word
 * is zero, stores nothing and returns ~2.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_str_movs__0823818a(uint32_t src, uint32_t dst1, uint32_t dst2, uint32_t a3)
{
    uint32_t v = *(uint32_t *)(uintptr_t)src;
    if (v == 0) {
        return ~2u;
    }
    *(uint32_t *)(uintptr_t)dst1 = v;
    *(uint32_t *)(uintptr_t)dst2 = v;
    return 0;
}
