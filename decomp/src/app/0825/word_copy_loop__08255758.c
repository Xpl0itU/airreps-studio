/*
 * word_copy_loop__08255758 — S865 stock function at 0x08255758.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * If the byte at obj is 0x53, copies the two words reached through the pointer at obj+0x10 to out1 and out2; returns obj.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__08255758(uint32_t obj, uint32_t out1, uint32_t out2, uint32_t a3)
{
    uint32_t linked;

    if (*(uint8_t *)((uint8_t *)(uintptr_t)obj + 0) != 0x53) {
        return obj;
    }
    linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x10);
    *(uint32_t *)((uint8_t *)(uintptr_t)out1 + 0) = *(uint32_t *)((uint8_t *)(uintptr_t)linked + 0);
    linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x10);
    *(uint32_t *)((uint8_t *)(uintptr_t)out2 + 0) = *(uint32_t *)((uint8_t *)(uintptr_t)linked + 4);
    return obj;
}
