/*
 * app_fn_082FCBE4 -- S865 stock function at 0x082fcbe4.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is retained as the working struct: two calls
 * receive pointers into it and the loads below read back
 * what they leave at the render's own offsets.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d8dd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f7e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082fcbe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t v = ext_081d8dd8(a0, a1, a2, a3);
    const uint32_t out = 0x142470A4u;
    ext_082f7e20(1u, (uint32_t)(uintptr_t)(_frame + 784) + 0x48u, a2, a3);
    *(volatile uint32_t *)(uintptr_t)(out + 396u) = *(uint32_t *)(_frame + 856);
    *(volatile uint32_t *)(uintptr_t)(out + 400u) = *(uint32_t *)(_frame + 892);
    *(volatile uint32_t *)(uintptr_t)(out + 404u) = *(uint32_t *)(_frame + 932);
    uint32_t w968 = *(uint32_t *)(_frame + 968);
    *(volatile uint32_t *)(uintptr_t)(out + 408u) = w968;
    uint32_t ret = ext_082f7e20(9u, (uint32_t)(uintptr_t)(_frame + 784),
                                a2, w968);
    *(volatile uint32_t *)(uintptr_t)(out + 412u) = *(uint32_t *)(_frame + 784);
    uint32_t w820 = *(uint32_t *)(_frame + 820);
    if (v == 6u) v = *(uint32_t *)(_frame + 856);
    *(volatile uint32_t *)(uintptr_t)(out + 416u) = w820;
    *(volatile uint32_t *)(uintptr_t)(out + 420u) = v;
    return ret;
}
