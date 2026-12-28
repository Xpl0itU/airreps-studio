/*
 * sum_strided_words__0823f23c -- S865 stock function at 0x0823f23c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The accumulator reload at
 * the loop head (including the exiting iteration) is the
 * render's own. Returns a0 + 4.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t sum_strided_words__0823f23c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t G = 0x1423A00Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 4) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 8) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 12) = a1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 16) = 0u;
    *(volatile uint32_t *)(uintptr_t)G = a0;
    uint32_t i = 0;
    for (;;) {
        uint32_t acc = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 16);
        if (i == a1) {
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 20) = acc;
            break;
        }
        acc += *(volatile uint32_t *)((uint8_t *)(uintptr_t)(a0 + 4u)
                                       + (i << 3));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 16) = acc;
        i++;
    }
    return a0 + 4u;
}
