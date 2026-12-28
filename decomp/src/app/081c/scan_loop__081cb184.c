/*
 * scan_loop__081cb184 — S865 stock function at 0x081cb184.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Counts the bytes before the first zero byte at str (a strlen).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__081cb184(uint32_t str, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t n = 0;
    while (*(uint8_t *)(uintptr_t)(str + n) != 0) {
        n++;
    }
    return n;
}
