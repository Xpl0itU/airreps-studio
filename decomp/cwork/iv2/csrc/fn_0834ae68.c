/*
 * app_fn_0834AE68 -- S865 stock function at 0x0834ae68.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained with the render's zeroing
 * prelude: frame + 1000 and frame + 1008 are passed to
 * the second callee, and the slot at frame + 1008 is the
 * return value, updated in place exactly as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834ae10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834ae68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 996) = a0;
    uint32_t t = ext_0835e52c(a0, a1, a2, a3);
    *(volatile uint16_t *)(_frame + 1004) = 0u;
    *(volatile uint32_t *)(_frame + 1000) = t;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x0402445Cu;
    uint32_t w = *(volatile uint32_t *)(_frame + 996);
    uint32_t u = ext_0834ae10((uint32_t)(uintptr_t)(_frame + 992) + 0x10u,
                              (uint32_t)(uintptr_t)(_frame + 992) + 8u,
                              w, b);
    if (u == 0) {
        uint32_t slot = *(volatile uint32_t *)(_frame + 1008);
        slot = ((slot & ~0xF0000000u) & ~0x3u) + 4u;
        *(volatile uint32_t *)(_frame + 1008) = slot;
    }
    return *(volatile uint32_t *)(_frame + 1008);
}
