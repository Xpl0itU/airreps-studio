/*
 * app_fn_08240C60 -- S865 stock function at 0x08240c60.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a byte at
 * _frame + 1012 is written before the calls and
 * the struct base _frame + 1000 is passed to
 * ext_081d060c and stored on the failure path,
 * so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d060c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08241650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309040(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08240c60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint8_t *)(_frame + 1012) = 4u;
    ext_08309040(5u, 5u, a2, a3);
    ext_08309040(4u, 5u, a2, a3);
    ext_081d060c(1u, (uint32_t)(uintptr_t)(_frame + 1000) + 12u, a2, a3);
    *(volatile uint8_t *)(uintptr_t)0x1423A42Cu = 0x27u;
    uint32_t v = ext_08241650(0x142077C4u,
                              (uint32_t)(uintptr_t)(_frame + 1000) + 12u,
                              0x27u, 0x1423A42Cu);
    if (v != 0) return 0xFFFFFFFFu;
    *(volatile uint32_t *)(_frame + 1000) = 0x08240CD5u;
    uint32_t w = ext_08309920(0x0831683Bu, 0x0Fu, 0u, 0u);
    *(volatile uint32_t *)(uintptr_t)0x1423A428u = w;
    return 0;
}
