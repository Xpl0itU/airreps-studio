/*
 * leaf_ldr_cbz_ldrb_ldrb__08281f50 — S865 stock function at 0x08281F50.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns 1 when the word at obj is 0 or the byte at that pointer +4 equals the byte at other; else 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_ldrb_ldrb__08281f50(uint32_t obj, uint32_t other, uint32_t a2, uint32_t a3)
{
    uint32_t linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0);

    if (linked == 0) {
        return 1;
    }
    {
        uint32_t byte_a = *(uint8_t *)((uint8_t *)(uintptr_t)linked + 4);
        uint32_t byte_b = *(uint8_t *)((uint8_t *)(uintptr_t)other + 0);

        return (byte_a - byte_b == 0) ? 1u : 0u;
    }
}
