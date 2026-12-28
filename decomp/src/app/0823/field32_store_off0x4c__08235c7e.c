/*
 * field32_store_off0x4c__08235c7e — S865 stock function at 0x08235c7e.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Stores value as a word at offset 0x4c of the object at obj.
 */
#include <stdint.h>
#include <stddef.h>

void field32_store_off0x4c__08235c7e(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)(obj + 0x4c) = value;
}
