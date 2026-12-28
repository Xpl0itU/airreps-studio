/*
 * scan_loop__082d3df0 — S865 stock function at 0x082D3DF0.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Follows the pointer at obj+0x2ac: returns 0 if it is null or its byte at +0x31 is not 1; else returns the byte at +0xe when the byte at +0 is 3, else the byte at +0xd.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082d3df0(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x2ac);

    if (linked == 0) {
        return 0;
    }
    if (*(uint8_t *)((uint8_t *)(uintptr_t)linked + 0x31) != 1) {
        return 0;
    }
    if (*(uint8_t *)((uint8_t *)(uintptr_t)linked + 0) == 3) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)linked + 0xe);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)linked + 0xd);
}
