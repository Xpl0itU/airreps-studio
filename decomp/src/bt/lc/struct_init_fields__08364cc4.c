/*
 * struct_init_fields__08364cc4 — S865 stock function at 0x08364CC4.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores value as a byte at obj+6 and value-1 as a byte at obj+5; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08364cc4(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 6) = (uint8_t)value;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 5) = (uint8_t)(value - 1);
    return obj;
}
