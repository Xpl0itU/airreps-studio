/*
 * struct_init_fields__082d2e0c — S865 stock function at 0x082D2E0C.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Initialises fields of the record at obj: byte 1 at +0, word_val at +4, byte_val at +16; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__082d2e0c(uint32_t obj, uint32_t byte_val, uint32_t word_val, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)obj = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x10) = (uint8_t)byte_val;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 4) = word_val;
    return obj;
}
