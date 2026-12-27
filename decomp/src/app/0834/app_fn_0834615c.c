/*
 * app_fn_0834615C -- S865 stock function at 0x0834615c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is retained: the render reads the word at
 * _frame + 1024, above its own saved slots, as the copy
 * source; that read is transcribed verbatim.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083460a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834615c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a3 > 0x14u) return a0;
    uint32_t src = *(volatile uint32_t *)(_frame + 1024);
    uint32_t end = src + (a3 << 2);
    uint32_t dst = (uint32_t)(uintptr_t)(_frame + 880) + 0x28u;
    uint32_t cur = src;
    while (cur != end) {
        *(volatile uint32_t *)(uintptr_t)dst
            = *(volatile uint32_t *)(uintptr_t)cur;
        cur += 4u;
        dst += 4u;
    }
    *(volatile uint32_t *)(_frame + 912) = 0u;
    *(volatile uint32_t *)(_frame + 880)
        = (uint32_t)(uintptr_t)(_frame + 880) + 8u;
    *(volatile uint32_t *)(_frame + 904)
        = (uint32_t)(uintptr_t)(_frame + 880) + 0x28u;
    *(volatile uint32_t *)(_frame + 908) = a3 << 2;
    return ext_083460a8(a0, a1, 0x11u, a2);
}
