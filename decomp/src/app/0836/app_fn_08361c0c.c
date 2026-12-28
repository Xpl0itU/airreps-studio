/*
 * app_fn_08361C0C -- S865 stock function at 0x08361c0c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The destination is the render's
 * base-plus-12 pointer arithmetic transcribed directly;
 * the six tail bytes copy in the render's order. The
 * return value is the base pointer, unchanged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08361c0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t base = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x04025B98u
                                           + 236);
    uint32_t dst = base + 12;
    *(volatile uint16_t *)(uintptr_t)base = (uint16_t)0x0000000Cu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst - 3) = (uint8_t)0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst - 2) = (uint8_t)0u;
    uint32_t src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    *(volatile uint8_t *)(uintptr_t)dst = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 1) =
        *(volatile uint8_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 8) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x04025B98u + 232);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 2) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 6);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 3) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 7);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 4) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 8);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 5) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 9);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 6) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 10);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 7) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 11);
    return base;
}
