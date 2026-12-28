/*
 * app_fn_082596A4 -- S865 stock function at 0x082596a4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The six-byte copy stores the
 * source bytes in the render's order (2, 3, 0, 1, 4, 5).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082596a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    if (a0 == 0) {
        ext_08309260(0x08339008u, 0x060B5771u, 0u, a3);
        return 0x03FFFFF1u;
    }
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    ext_08309260(0x08339008u, 0x060B57C3u, 1u, b4);
    b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (b4 == 0x20u) {
        uint32_t src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
        const uint32_t D = 0x1423B243u;
        uint32_t v;
        v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 2);
        *(volatile uint8_t *)(uintptr_t)D = (uint8_t)v;
        v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 3);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 1) = (uint8_t)v;
        v = *(volatile uint8_t *)(uintptr_t)src;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 2) = (uint8_t)v;
        v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 1);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 3) = (uint8_t)v;
        uint32_t v4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 4);
        uint32_t v5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 5);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 4) = (uint8_t)v4;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 5) = (uint8_t)v5;
    }
    return 0;
}
