/*
 * field_shuffle__0829b5ce — S865 stock function at 0x0829B5CE.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Packs a record at out: halfword 12 at +0, byte_a at +10, byte_b at +11; returns byte_a.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field_shuffle__0829b5ce(uint32_t byte_a, uint32_t byte_b, uint32_t out, uint32_t a3)
{
    *(uint16_t *)((uint8_t *)(uintptr_t)out + 0) = (uint16_t)12;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xa) = (uint8_t)byte_a;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xb) = (uint8_t)byte_b;
    return byte_a;
}
