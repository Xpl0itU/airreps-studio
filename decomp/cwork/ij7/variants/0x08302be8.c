/*
 * field32_load_r0_off0xc__08302be8 — S865 stock function at 0x08302BE8.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the word at obj+12.
 */
#include <stdint.h>

uint32_t field32_load_r0_off0xc__08302be8(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint32_t *)((uint8_t *)obj + 12);
}
