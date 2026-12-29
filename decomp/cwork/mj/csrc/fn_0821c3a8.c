/*
 * app_fn_0821C3A8 -- S865 stock function at 0x0821c3a8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The ITTT arms are the single
 * (src word at +16) + 1 == 0 test. The two packing steps
 * keep the render's widths: a halfword store, then a byte
 * store over its low byte.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821c3a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t src = ext_082186b0(a0, a1, a2, a3);
    *(volatile uint32_t *)(uintptr_t)a0 = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 32);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 20);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 10);
    uint32_t f1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 24);
    uint32_t packed = (h & ~0xFFF0u) | ((f1 << 4) & 0xFFF0u);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 10) =
        (uint16_t)packed;
    uint32_t w16 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 16);
    uint32_t packed2 = (packed & ~0xFu) | (w16 & 0xFu);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 10) =
        (uint8_t)packed2;
    uint32_t w16b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src
                                          + 16);
    if (w16b + 1u == 0) {
        uint32_t cur = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0
                                             + 10);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 10) =
            (uint8_t)(cur & ~0xFu);
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 10);
    uint32_t w28 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 28);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 6) = (uint16_t)w28;
    uint32_t u = ext_082e6dd4(src, w16, 0u, w28);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint16_t)u;
    uint32_t v = ext_08218d7c(u, w16, 0u, w28);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 20) = v;
    return v;
}
