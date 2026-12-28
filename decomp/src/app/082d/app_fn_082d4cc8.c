/*
 * app_fn_082D4CC8 -- S865 stock function at 0x082d4cc8.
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

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d4cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    const uint32_t base = 0x04297350u;
    ext_082665c0(base, 0u, 0x3D0u, a3);
    uint32_t link = base + 0xD4u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 212) = link;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 216) = link;
    uint32_t link2 = base + 0xDCu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 220) = link2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 224) = link2;
    uint32_t cur = base;
    uint32_t i = 7;
    for (;;) {
        i = (i - 1u) & 0xFFu;
        uint32_t slot = cur + 0x1Cu;
        if (i == 0) break;
        cur = cur + 0x2Cu;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 16) = cur;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 20) = cur;
        uint32_t head = *(volatile uint32_t *)(
            (uint8_t *)(uintptr_t)base + 212);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 16) = head;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 20) = link;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)head + 4) = cur;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 212) = cur;
        cur = slot;
    }
    return base;
}
