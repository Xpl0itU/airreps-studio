/*
 * timestamp_pair_difference__0835ea44 -- S865 stock function at 0x0835ea44.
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

uint32_t timestamp_pair_difference__0835ea44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t dh = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4)
               - *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)a0 & 0x0FFFFFFCu;
    uint32_t w1 = *(volatile uint32_t *)(uintptr_t)a1 & 0x0FFFFFFCu;
    uint32_t dw = w0 - w1;
    uint32_t t = (dh + 0x9C4u) & 0xFFFFu;
    uint32_t v = (dw - 4u) + t / 0x271u;
    *(volatile uint32_t *)(uintptr_t)a2 = v & ~0xF0000000u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 4)
        = (uint16_t)(t - 0x9C4u * (t / 0x9C4u));
    return 0x0FFFFFFCu;
}
