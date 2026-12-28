/*
 * leaf_ldrb_ldrb_subs_rsbs__08274eea — S865 stock function at 0x08274eea.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrb_ldrb_subs_rsbs__08274eea(uint32_t obj, uint32_t other, uint32_t a2, uint32_t a3)
{
    uint32_t x = *(uint8_t *)(uintptr_t)(obj + 0x20);
    uint32_t y = *(uint8_t *)(uintptr_t)other;
    uint32_t t = x - y;
    uint32_t neg = 0 - t;
    uint32_t carry = (t == 0) ? 1u : 0u; /* rsbs carry: set when there is no borrow */
    return neg + t + carry;
}
