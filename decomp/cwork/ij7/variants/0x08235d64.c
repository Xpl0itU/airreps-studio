/*
 * leaf_cmp_ite_mvn_mov__08235d64 — S865 stock function at 0x08235D64.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns ~0x1b00 when value is 0, else 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_ite_mvn_mov__08235d64(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value == 0) {
        return ~0x1b00u;
    }
    return 0;
}
