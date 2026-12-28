/*
 * field32_store_off2__082d57ec — S865 stock function at 0x082D57EC.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Stores value as a word at base + index*4; returns base.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_store_off2__082d57ec(uint32_t base, uint32_t value, uint32_t index, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)base + (index << 2)) = value;
    return base;
}
