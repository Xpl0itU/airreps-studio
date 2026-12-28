/*
 * field8_store_off0x10__081f70b0 — S865 stock function at 0x081f70b0.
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

uint32_t field8_store_off0x10__081f70b0(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj != 0) {
        *(uint8_t *)(uintptr_t)(obj + 0x10) = 0;
    }
    return obj;
}
