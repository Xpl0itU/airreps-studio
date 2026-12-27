/*
 * app_fn_083558AC -- S865 stock function at 0x083558ac.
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

uint32_t fn_083558ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)a0;
    if ((w & 0x150000u) != 0x10000u) return a0;
    const uint32_t g = 0x142453B4u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 12) = a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 19)
        = (uint8_t)((w >> 16) & 1u);
    if (w & 0x100000u) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 18) = 1u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 27)
            = (uint8_t)(*(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 27)
                        + 1u);
    }
    if (w & 0x40000u) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 17) = 1u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 26)
            = (uint8_t)(*(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 26)
                        + 1u);
    }
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 1392u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 20)
        = (uint8_t)((w2 >> 24) & 1u);
    if (w2 & 0x1000000u) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2)
            = (uint8_t)((b & ~0x15u) | 1u);
    }
    return a0;
}
