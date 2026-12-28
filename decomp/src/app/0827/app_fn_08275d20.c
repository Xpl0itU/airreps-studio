/*
 * app_fn_08275D20 -- S865 stock function at 0x08275d20.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame slots are the log calls' stack-passed
 * payload area, written immediately before the calls,
 * so the frame and its stores stay. The argument
 * registers are tracked explicitly (r0v/r1v/r2v) where
 * calls leave values in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274ef8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08275d20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint32_t *)(_frame + 1000) = a0;
    *(volatile uint32_t *)(_frame + 1004) = a1;
    *(volatile uint32_t *)(_frame + 1008) = a2;
    *(volatile uint32_t *)(_frame + 1012) = a3;
    *(volatile uint32_t *)(_frame + 1012) = a0;
    uint32_t v = ext_08274ef8(a0, a1, a2, a3);
    uint32_t obj = *(volatile uint32_t *)(_frame + 1012);
    uint32_t obj2;
    if (v != 0) {
        obj2 = *(volatile uint32_t *)(uintptr_t)v;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 10) = 1u;
    } else {
        obj2 = 0;
    }
    *(volatile uint32_t *)(_frame + 1000) = obj2;
    uint32_t r0v = ext_081fc2e4(0x0830F803u, 0x0604BE7Bu, 2u, obj);
    uint32_t r1v = 0x0604BE7Bu;
    uint32_t r2v = 2u;
    if (obj2 == 0) return 0x10000004u;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj2 + 25);
    if (b != 0) {
        *(volatile uint32_t *)(_frame + 1000) = b;
        *(volatile uint32_t *)(_frame + 1004) = 5u;
        r0v = ext_081fc33c(0x0830F803u, 0x0604BE25u, 3u, obj2);
        r1v = 0x0604BE25u;
        r2v = 3u;
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj2 + 25) = 5u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj2 + 26) = 0x13u;
    ext_08275c34(r0v, r1v, r2v, 0x13u);
    return 0;
}
