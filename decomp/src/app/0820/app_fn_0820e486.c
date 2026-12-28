/*
 * app_fn_0820e486 — S865 stock function at 0x0820e486.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Null-guarded wrapper: a null first argument returns at
 * once; anything else forwards unchanged.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820e486(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return obj;
    }
    return ext_08309e90(obj, a1, a2, a3);
}
