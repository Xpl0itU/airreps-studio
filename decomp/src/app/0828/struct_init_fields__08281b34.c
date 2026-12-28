/*
 * struct_init_fields__08281b34 — S865 stock function at 0x08281b34.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Stores the low halfword of value as two bytes at obj (high
 * byte at offset 1 first, as in the original).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08281b34(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)(obj + 1) = (uint8_t)(value >> 8);
    *(uint8_t *)(uintptr_t)obj = (uint8_t)value;
    return obj;
}
