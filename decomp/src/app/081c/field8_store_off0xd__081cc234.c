/*
 * field8_store_off0xd__081cc234 — S865 stock function at 0x081CC234.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores byte 3 at obj+0xd; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off0xd__081cc234(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xd) = (uint8_t)3;
    return obj;
}
