/*
 * leaf_cmp_ite_mov_mov__08249f20 — S865 stock function at 0x08249F20.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns 3 when value is 0, else 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_ite_mov_mov__08249f20(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value == 0) ? 3u : 0u;
}
