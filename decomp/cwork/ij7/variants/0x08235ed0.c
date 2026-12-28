/*
 * field8_store_off0xe3__08235ed0 — S865 stock function at 0x08235ED0.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores value as a byte at obj+0xe3; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off0xe3__08235ed0(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xe3) = (uint8_t)value;
    return obj;
}
