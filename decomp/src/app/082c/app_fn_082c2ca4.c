/*
 * app_fn_082C2CA4 -- S865 stock function at 0x082c2ca4.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c2ca4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint8_t *s = (const uint8_t *)(uintptr_t)a1;
    uint8_t *d = (uint8_t *)(uintptr_t)a0;
    uint32_t mode = *(volatile uint8_t *)(uintptr_t)0x14242EC8u;
    if (mode != 0 && mode != 1u && mode != 2u) return a0;
    *(volatile uint8_t *)(d + 3)
        = (uint8_t)(((*(const volatile uint8_t *)(s + 5) & 3u) << 6)
                    | (*(const volatile uint8_t *)(s + 4) >> 2));
    *(volatile uint8_t *)(d + 4)
        = (uint8_t)(((*(const volatile uint8_t *)(s + 6) & 3u) << 6)
                    | (*(const volatile uint8_t *)(s + 5) >> 2));
    *(volatile uint8_t *)(d + 5)
        = (uint8_t)(((*(const volatile uint8_t *)(s + 7) & 3u) << 6)
                    | (*(const volatile uint8_t *)(s + 6) >> 2));
    *(volatile uint8_t *)(d + 6) = *(const volatile uint8_t *)(s + 8);
    *(volatile uint8_t *)(d + 7) = *(const volatile uint8_t *)(s + 9);
    *(volatile uint8_t *)(d + 8) = *(const volatile uint8_t *)(s + 10);
    if (mode == 0) {
        *(volatile uint8_t *)(d + 12) = *(const volatile uint8_t *)(s + 11);
        *(volatile uint8_t *)(d + 13) = *(const volatile uint8_t *)(s + 12);
        *(volatile uint8_t *)(d + 14) = *(const volatile uint8_t *)(s + 13);
        *(volatile uint8_t *)(d + 10) = 0u;
        *(volatile uint8_t *)(d + 11) = 0u;
    } else {
        *(volatile uint8_t *)(d + 11) = *(const volatile uint8_t *)(s + 11);
        *(volatile uint8_t *)(d + 12) = *(const volatile uint8_t *)(s + 12);
        *(volatile uint8_t *)(d + 13) = *(const volatile uint8_t *)(s + 13);
        *(volatile uint8_t *)(d + 10) = 0u;
    }
    return a0;
}
