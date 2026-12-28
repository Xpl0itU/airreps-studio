/*
 * field8_load_r0_off0x2e0__082bb808 — S865 stock function at 0x082BB808.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the byte at obj+0x2e0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_load_r0_off0x2e0__082bb808(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x2e0);
}
