/*
 * scan_loop__082aeac8 — S865 stock function at 0x082AEAC8.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Signed-byte comparison of the first bytes at left and right: returns 1, 0 or -1.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082aeac8(uint32_t left, uint32_t right, uint32_t a2, uint32_t a3)
{
    int32_t lc = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)left + 0);
    int32_t rc = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)right + 0);

    if (lc > rc) {
        return 1;
    }
    if (lc < rc) {
        return 0xffffffffu;
    }
    return 0;
}
