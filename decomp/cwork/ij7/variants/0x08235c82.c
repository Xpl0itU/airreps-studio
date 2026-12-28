/*
 * field32_store_off0x50__08235c82 — S865 stock function at 0x08235C82.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores value as a word at obj+0x50; returns nothing.
 */
#include <stdint.h>

void field32_store_off0x50__08235c82(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)obj + 80) = value;
}
