/*
 * app_fn_082B2C50 -- S865 stock function at 0x082b2c50.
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

uint32_t ext_08309c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b2c50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t mask = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 752u);
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x14242C4Cu;
    for (uint32_t i = 0;; i++) {
        if (i == 8u) return 0xFFu;
        uint32_t bit = 1u << (i & 0xFFu);
        if ((bit & mask) == 0) continue;
        uint32_t w0 = *(volatile uint8_t *)(uintptr_t)a0;
        uint32_t w1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
        uint32_t w4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
        uint32_t w2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
        uint32_t w3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
        uint32_t w5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
        uint32_t lo = w0 | (w1 << 8) | (w2 << 16);
        uint32_t mid = w3 | (w4 << 8);
        uint32_t hi = mid | (w5 << 16);
        uint32_t t = ext_08309c00(base + 0x30u * i + 0x10u, hi, a2, mid);
        if (lo == t) return i & 0xFFu;
    }
}
