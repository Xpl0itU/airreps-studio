/*
 * app_fn_0827bcec — S865 stock function at 0x0827bcec.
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

uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0827bcec(uint32_t x, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08281af0(0, x + 9, a2, a3) + 9;
}
