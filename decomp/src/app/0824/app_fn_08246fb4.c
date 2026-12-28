/*
 * app_fn_08246FB4 -- S865 stock function at 0x08246fb4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: frame + 1004 is passed to
 * the callee, so the render's zeroing prelude stays; the
 * dead saves are dropped. Every failure exit returns
 * 0xFFFFFFFF, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08246fb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    const uint32_t G = 0x1423AC10u;
    const uint32_t H = 0x142077E8u;
    *(volatile uint32_t *)(_frame + 1004) = 0x10u;
    uint32_t t = ext_081e63e0(0xFC0Cu, G,
                              (uint32_t)(uintptr_t)(_frame + 1004), 0x10u);
    if (t != 0)
        return 0xFFFFFFFFu;
    if (*(volatile uint8_t *)(uintptr_t)G
        != *(volatile uint8_t *)((uint8_t *)(uintptr_t)H + 16))
        return 0xFFFFFFFFu;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 1)
        != *(volatile uint8_t *)((uint8_t *)(uintptr_t)H + 17))
        return 0xFFFFFFFFu;
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2);
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)b2;
    return t;
}
