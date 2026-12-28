/*
 * app_fn_0833A06C -- S865 stock function at 0x0833a06c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: two callees receive
 * pointers into it (frame + 1012 and frame + 1008) and one
 * call reloads a1 from its slot, so the entry saves of a0
 * and a1 and the render's zeroing prelude stay; the dead
 * saves are dropped. The two countdown loops run their
 * register RMW bodies ten times each, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fcf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833fd30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833fd60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833ffb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08340010(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833a06c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = a0;
    *(uint32_t *)(_frame + 1012) = a1;
    const uint32_t R = 0xA0070000u;
    uint32_t t = ext_0833ffb0(0x12u, a1, a2, a3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)R;
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)R;
    uint32_t c2 = w2 << 0x11u;
    if ((w2 & 0x4000u) != 0) {
        uint32_t v = *(volatile uint32_t *)(uintptr_t)R;
        *(volatile uint32_t *)(uintptr_t)R = v | 0x8000u;
        v = *(volatile uint32_t *)(uintptr_t)R;
        *(volatile uint32_t *)(uintptr_t)R = v & ~0x8000u;
        c2 = v & ~0x8000u;
    }
    if ((w & 0x700000u) != 0) {
        ext_0833fd30((uint32_t)(uintptr_t)(_frame + 1012), w, c2, R);
        uint32_t n = 0xBu;
        for (;;) {
            n -= 1u;
            if (n == 0)
                break;
            uint32_t v = *(volatile uint32_t *)(uintptr_t)R;
            *(volatile uint32_t *)(uintptr_t)R = v | 0xE0000u;
        }
        uint32_t m = 0xBu;
        for (;;) {
            m -= 1u;
            if (m == 0)
                break;
            uint32_t v = *(volatile uint32_t *)(uintptr_t)R;
            *(volatile uint32_t *)(uintptr_t)R = v & ~0xE0000u;
        }
        t = ext_08340010(*(uint32_t *)(_frame + 1012), w, 0u, R);
        uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x04249350u;
        if (flag == 0) {
            *(volatile uint8_t *)(uintptr_t)0x04249350u = 1u;
            *(volatile uint32_t *)(uintptr_t)0x0402452Cu = 0u;
            *(volatile uint32_t *)(uintptr_t)0x04024530u = 0u;
            t = ext_0833fd60(1u, 0x0402452Cu, flag, 0x04024530u);
        }
    }
    {
        uint32_t v = *(volatile uint32_t *)(uintptr_t)R;
        *(volatile uint32_t *)(uintptr_t)R = v | 0x100u;
        v = *(volatile uint32_t *)(uintptr_t)R;
        *(volatile uint32_t *)(uintptr_t)R = v & ~0x100u;
        c2 = v & ~0x100u;
    }
    t = ext_0833fcf0(0x12u, w, c2, R);
    uint32_t f1 = *(volatile uint8_t *)(uintptr_t)0x04249350u;
    if (f1 != 0) {
        uint32_t f2 = *(volatile uint8_t *)(uintptr_t)0x142096B5u;
        if (f2 != 0)
            t = ext_0833fd60(1u, (uint32_t)(uintptr_t)(_frame + 1008),
                             c2, f2);
    }
    return t;
}
