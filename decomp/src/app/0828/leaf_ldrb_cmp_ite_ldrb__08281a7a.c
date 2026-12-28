/*
 * leaf_ldrb_cmp_ite_ldrb__08281a7a — S865 stock function at 0x08281A7A.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns the byte at obj+6 when the byte at obj+1 is 0xe, else the byte at obj+3.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrb_cmp_ite_ldrb__08281a7a(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (*(uint8_t *)((uint8_t *)(uintptr_t)obj + 1) == 0xe) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)obj + 6);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)obj + 3);
}
