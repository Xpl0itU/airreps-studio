/*
 * struct_init_fields__0833d9bc — S865 stock function at 0x0833D9BC.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Initialises the record at obj: -1 at +8, obj+8 at +0xc, +4 and +0x10, 0 at +0; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__0833d9bc(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t self = obj + 8;

    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 8) = 0xffffffffu;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0xc) = self;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 4) = self;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x10) = self;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0) = 0;
    return obj;
}
