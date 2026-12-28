/*
 * leaf_ldr_ldr_subs_bx__083611ee — S865 stock function at 0x083611EE.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the word at left minus the word at right.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldr_subs_bx__083611ee(uint32_t left, uint32_t right, uint32_t a2, uint32_t a3)
{
    uint32_t lv = *(uint32_t *)((uint8_t *)(uintptr_t)left + 0);
    uint32_t rv = *(uint32_t *)((uint8_t *)(uintptr_t)right + 0);

    return lv - rv;
}
