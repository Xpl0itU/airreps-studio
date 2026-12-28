/*
 * struct_init_fields__082d3134 — S865 stock function at 0x082D3134.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Writes a 4-byte group at out+0xc: byte 1, then byte1, byte2, byte3; returns out.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__082d3134(uint32_t out, uint32_t byte1, uint32_t byte2, uint32_t byte3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xc) = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xd) = (uint8_t)byte1;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xe) = (uint8_t)byte2;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xf) = (uint8_t)byte3;
    return out;
}
