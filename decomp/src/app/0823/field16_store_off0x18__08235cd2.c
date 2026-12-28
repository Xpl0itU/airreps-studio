/*
 * field16_store_off0x18__08235cd2 — S865 stock function at 0x08235CD2.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores halfword 0 at obj+0x18; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field16_store_off0x18__08235cd2(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint16_t *)((uint8_t *)(uintptr_t)obj + 0x18) = (uint16_t)0;
    return obj;
}
