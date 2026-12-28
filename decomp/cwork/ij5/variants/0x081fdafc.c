/*
 * app_fn_081fdafc — S865 stock function at 0x081fdafc.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Tail-forwarding wrapper: all four arguments pass through
 * to the callee unchanged.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_081fdafc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08221a30(a0, a1, a2, a3);
}
