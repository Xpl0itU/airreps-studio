/*
 * app_fn_081D6D98 -- S865 stock function at 0x081d6d98.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is the log calls' stack-passed
 * payload area at _frame + 976, rebuilt before
 * each call, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d6d98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    const uint32_t b = 0x040243D4u;
    uint32_t p1 = *(volatile uint32_t *)(uintptr_t)(b + 4u);
    uint32_t p2 = *(volatile uint32_t *)(uintptr_t)(b + 8u);
    *(volatile uint32_t *)(_frame + 1012)
        = *(volatile uint8_t *)(uintptr_t)(b + 12u);
    *(volatile uint32_t *)(_frame + 1008)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p1 + 2);
    *(volatile uint32_t *)(_frame + 1004)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p1 + 1);
    *(volatile uint32_t *)(_frame + 1000)
        = *(volatile uint8_t *)(uintptr_t)p1;
    *(volatile uint32_t *)(_frame + 996)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p2 + 12);
    *(volatile uint32_t *)(_frame + 992)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p2 + 10);
    *(volatile uint32_t *)(_frame + 988)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p2 + 8);
    *(volatile uint32_t *)(_frame + 984)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p2 + 6);
    *(volatile uint32_t *)(_frame + 980)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p2 + 4);
    *(volatile uint32_t *)(_frame + 976)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p2 + 2);
    ext_0830a300(0x08339318u, 0x06009BB6u, 0x0Bu,
                 *(volatile uint16_t *)(uintptr_t)p2);
    *(volatile uint32_t *)(_frame + 1004)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 29u);
    *(volatile uint32_t *)(_frame + 1000)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 28u);
    *(volatile uint32_t *)(_frame + 996)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 27u);
    *(volatile uint32_t *)(_frame + 992)
        = *(volatile uint8_t *)(uintptr_t)(b + 26u);
    *(volatile uint32_t *)(_frame + 988)
        = *(volatile uint8_t *)(uintptr_t)(b + 24u);
    *(volatile uint32_t *)(_frame + 984)
        = *(volatile uint8_t *)(uintptr_t)(b + 25u);
    uint32_t p3 = *(volatile uint32_t *)(uintptr_t)(b + 16u);
    *(volatile uint32_t *)(_frame + 980)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p3 + 8);
    *(volatile uint32_t *)(_frame + 976)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p3 + 4);
    uint32_t v = ext_08309260(0x08339318u, 0x06009C16u, 9u,
                              *(volatile uint32_t *)(uintptr_t)p3);
    if (*(volatile uint8_t *)(uintptr_t)(b + 36u) != 7u) return v;
    *(volatile uint32_t *)(_frame + 1004)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 44u);
    *(volatile uint32_t *)(_frame + 1000)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 43u);
    *(volatile uint32_t *)(_frame + 996)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 42u);
    *(volatile uint32_t *)(_frame + 992)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 41u);
    *(volatile uint32_t *)(_frame + 988)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 40u);
    *(volatile uint32_t *)(_frame + 984)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 39u);
    *(volatile uint32_t *)(_frame + 980)
        = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(b + 38u);
    *(volatile uint32_t *)(_frame + 976)
        = *(volatile uint8_t *)(uintptr_t)(b + 37u);
    return ext_08309260(0x08339318u, 0x06009C71u, 9u,
                        *(volatile uint32_t *)(uintptr_t)p3);
}
