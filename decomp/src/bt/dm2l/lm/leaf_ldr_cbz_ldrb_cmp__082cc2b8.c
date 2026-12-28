/*
 * leaf_ldr_cbz_ldrb_cmp__082cc2b8 — S865 stock function at 0x082CC2B8.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * If the word at obj is non-null and the byte it points to equals match, stores value as a byte at obj+4; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_ldrb_cmp__082cc2b8(uint32_t obj, uint32_t value, uint32_t match, uint32_t a3)
{
    uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0);

    if (next != 0) {
        uint32_t tag = *(uint8_t *)((uint8_t *)(uintptr_t)next + 0);

        if (tag == match) {
            *(uint8_t *)((uint8_t *)(uintptr_t)obj + 4) = (uint8_t)value;
        }
    }
    return obj;
}
