/*
 * field64_store_off0xf0__08235d34 — S865 stock function at 0x08235d34.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Stores lo and hi as the two words at offsets 0xf0 and
 * 0xf4 of the object at obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field64_store_off0xf0__08235d34(uint32_t obj, uint32_t lo, uint32_t hi, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)(obj + 0xf0) = lo;
    *(uint32_t *)(uintptr_t)(obj + 0xf4) = hi;
    return obj;
}
