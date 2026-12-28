/*
 * leaf_ldrh_ldrh_tst_ite__08274edc — S865 stock function at 0x08274edc.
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

uint32_t leaf_ldrh_ldrh_tst_ite__08274edc(uint32_t obj, uint32_t other, uint32_t a2, uint32_t a3)
{
    uint32_t x = *(uint16_t *)(uintptr_t)(obj + 0x14);
    uint32_t y = *(uint16_t *)(uintptr_t)other;
    return (x & y) != 0 ? 1 : 0;
}
