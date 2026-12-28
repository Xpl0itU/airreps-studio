/*
 * field32_load_off0x11c__082e6088 — S865 stock function at 0x082E6088.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns bit 0 of the word at fixed address 0xb000011c; no parameter is read.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off0x11c__082e6088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t base = 0xb0000000u;
    uint32_t word = *(uint32_t *)((uint8_t *)(uintptr_t)base + 0x11c);

    return word & 1u;
}
