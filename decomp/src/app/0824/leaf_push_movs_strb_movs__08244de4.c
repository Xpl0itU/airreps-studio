/*
 * leaf_push_movs_strb_movs__08244de4 — S865 stock function at 0x08244de4.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Writes one constant byte to each of the four argument
 * addresses (0x15, 0, 0x7f, 0x10).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_movs_strb_movs__08244de4(uint32_t dst0, uint32_t dst1, uint32_t dst2, uint32_t dst3)
{
    *(uint8_t *)(uintptr_t)dst0 = 0x15;
    *(uint8_t *)(uintptr_t)dst1 = 0;
    *(uint8_t *)(uintptr_t)dst2 = 0x7f;
    *(uint8_t *)(uintptr_t)dst3 = 0x10;
    return 0;
}
