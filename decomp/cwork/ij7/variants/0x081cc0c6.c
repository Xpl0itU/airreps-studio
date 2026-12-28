/*
 * struct_init_fields__081cc0c6 — S865 stock function at 0x081CC0C6.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores byte 1 at obj+0x51 and obj+0x50; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__081cc0c6(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x51) = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x50) = (uint8_t)1;
    return obj;
}
