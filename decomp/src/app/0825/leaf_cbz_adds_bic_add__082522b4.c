/*
 * leaf_cbz_adds_bic_add__082522b4 — S865 stock function at 0x082522b4.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Adds size rounded up to a multiple of four to ptr; a null
 * ptr passes through unchanged.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_adds_bic_add__082522b4(uint32_t ptr, uint32_t size, uint32_t a2, uint32_t a3)
{
    if (ptr != 0) {
        ptr += (size + 3) & ~3u;
    }
    return ptr;
}
