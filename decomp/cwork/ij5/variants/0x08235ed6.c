/*
 * leaf_cmp_ite_mvn_mov__08235ed6 — S865 stock function at 0x08235ed6.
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

uint32_t leaf_cmp_ite_mvn_mov__08235ed6(uint32_t x, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return x == 0 ? ~0x1b00u : 0;
}
