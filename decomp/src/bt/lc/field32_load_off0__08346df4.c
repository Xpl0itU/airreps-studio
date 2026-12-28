/*
 * field32_load_off0__08346df4 — S865 stock function at 0x08346DF4.
 *
 * Task IJ8 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ8 / adjudication-ij8.json).
 *
 * Returns obj when obj is null; otherwise returns the 32-bit word at obj - 12 (cbz / ldr [r0, #-0xc] leaf).
 */
#include <stdint.h>

uint32_t field32_load_off0__08346df4(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return obj;
    }
    return *(uint32_t *)((uint8_t *)(uintptr_t)obj + -12);
}
