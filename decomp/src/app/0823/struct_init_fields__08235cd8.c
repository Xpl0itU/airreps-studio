/*
 * struct_init_fields__08235cd8 — S865 stock function at 0x08235cd8.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Zeroes the words at offsets 0xc and 0x10 and the
 * halfword at offset 0x18 of the object at obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08235cd8(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)(obj + 0xc) = 0;
    *(uint32_t *)(uintptr_t)(obj + 0x10) = 0;
    *(uint16_t *)(uintptr_t)(obj + 0x18) = 0;
    return obj;
}
