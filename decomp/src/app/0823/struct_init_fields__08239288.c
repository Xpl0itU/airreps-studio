/*
 * struct_init_fields__08239288 — S865 stock function at 0x08239288.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns -1 when obj is 0; else clears the byte at obj+0x34 and the word at obj+0x3c and returns 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08239288(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return 0xffffffffu;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x34) = (uint8_t)0;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x3c) = 0;
    return 0;
}
