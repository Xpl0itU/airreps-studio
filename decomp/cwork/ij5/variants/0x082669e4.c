/*
 * field32_load_off8__082669e4 — S865 stock function at 0x082669e4.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Loads the word at the fixed address 0xa2000008.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off8__082669e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint32_t *)(uintptr_t)(0xa2000000u + 8u);
}
