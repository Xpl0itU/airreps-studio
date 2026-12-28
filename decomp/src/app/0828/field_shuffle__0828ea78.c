/*
 * field_shuffle__0828ea78 — S865 stock function at 0x0828EA78.
 *
 * Task IJ8 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ8 / adjudication-ij8.json).
 *
 * Stores the constant 3 in the word pointed to by obj and returns 0; the first argument is not read.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field_shuffle__0828ea78(uint32_t a0, uint32_t obj, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)obj = 3;
    return 0;
}
