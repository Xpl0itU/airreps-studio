/*
 * app_fn_0822b1f4 — S865 stock function at 0x0822b1f4.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Reads the halfword at obj + 0x400 and the word at
 * obj + 0x404 and passes them to the callee as its second
 * and third arguments.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae88(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0822b1f4(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t half = *(uint16_t *)(uintptr_t)(obj + 0x400);
    uint32_t word = *(uint32_t *)(uintptr_t)(obj + 0x404);
    return ext_0822ae88(obj, half, word, a3);
}
