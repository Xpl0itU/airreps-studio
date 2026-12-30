/*
 * app_fn_081E3044 -- S865 stock function at 0x081e3044.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The copy's reloads and store
 * order are the render's own. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e3044(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t w12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12) = w12;
    uint32_t w16 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16) = w12 + w16;
    w16 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = w16;
    w12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    *(volatile uint32_t *)(uintptr_t)a0 = w12;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = w12;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 20) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 24) = 0xFFFFFFFFu;
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40) = w4;
    uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 44) = w4 + w8;
    w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36) = w8;
    w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 28) = w4;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32) = w4;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 56) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 52) = 0xFFFFFFFFu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 60) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 64) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 68) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 72) = 0u;
    return a0;
}
