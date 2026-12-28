/*
 * field32_load_off8__0834fa94 — S865 stock function at 0x0834FA94.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the word at obj+8, byte-swapped.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off8__0834fa94(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t word = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 8);

    return __builtin_bswap32(word);
}
