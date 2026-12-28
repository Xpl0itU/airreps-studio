/*
 * app_fn_0820c1e6 — S865 stock function at 0x0820c1e6.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Forwards to the callee (with a0 repeated as the fourth
 * argument) only when the first three arguments are all
 * non-null; otherwise returns a0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820c1e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0) {
        return a0;
    }
    return ext_08309de0(a0, a1, a2, a0);
}
