/*
 * app_fn_0826bbac — S865 stock function at 0x0826BBAC.
 *
 * Task IJ8 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ8 / adjudication-ij8.json).
 *
 * Wrapper: forwards all four arguments to ext_0826bba8 and returns its result.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826bba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0826bbac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0826bba8(a0, a1, a2, a3);
}
