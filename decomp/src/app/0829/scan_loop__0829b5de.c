/*
 * scan_loop__0829b5de — S865 stock function at 0x0829B5DE.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Returns 1 when the first three bytes at str are 'H', 'D', 'T', else 0.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0829b5de(uint32_t str, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint8_t *p = (const uint8_t *)(uintptr_t)str;

    if (p[0] != 0x48 || p[1] != 0x44) {
        return 0;
    }
    return (p[2] == 0x54) ? 1u : 0u;
}
