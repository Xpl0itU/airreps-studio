/*
 * struct_init_fields__081cc1d4 — S865 stock function at 0x081CC1D4.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Initialises fields of the record at obj: word 0 at +0x48, byte 1 at +0x20, byte 3 at +0x19 and +0xf; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__081cc1d4(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x48) = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x20) = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x19) = (uint8_t)3;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xf) = (uint8_t)3;
    return obj;
}
