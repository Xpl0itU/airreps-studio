/*
 * app_fn_08212e1c — S865 stock function at 0x08212e1c.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Calls the callee; on a non-null result, replaces it with
 * the halfword at offset 0x12 of the returned object.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08212e1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t obj = ext_08212ec4(a0, a1, a2, a3);
    if (obj != 0) {
        obj = *(uint16_t *)(uintptr_t)(obj + 0x12);
    }
    return obj;
}
