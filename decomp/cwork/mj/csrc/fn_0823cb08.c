/*
 * app_fn_0823CB08 -- S865 stock function at 0x0823cb08.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame holds the log call's stack-passed
 * payload at _frame + 984, written immediately
 * before the call, so the frame and its stores
 * stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823d38c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823cb08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    const uint32_t s = 0x14209E82u;
    const uint32_t d = 0x14239D48u;
    *(volatile uint16_t *)(uintptr_t)(d + 104u)
        = *(volatile uint16_t *)(uintptr_t)s;
    *(volatile uint16_t *)(uintptr_t)(d + 106u)
        = *(volatile uint16_t *)(uintptr_t)(s + 4u);
    *(volatile uint16_t *)(uintptr_t)(d + 110u)
        = *(volatile uint16_t *)(uintptr_t)(s + 6u);
    *(volatile uint16_t *)(uintptr_t)(d + 112u)
        = *(volatile uint16_t *)(uintptr_t)(s + 8u);
    uint32_t h10 = *(volatile uint16_t *)(uintptr_t)(s + 10u);
    uint32_t h14 = *(volatile uint16_t *)(uintptr_t)(s + 14u);
    *(volatile uint16_t *)(uintptr_t)(d + 4u) = (uint16_t)h14;
    const uint32_t s2 = 0x14209E96u;
    *(volatile uint16_t *)(uintptr_t)d = (uint16_t)h10;
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(s2 + 2u);
    uint32_t v = *(volatile uint8_t *)(uintptr_t)(s2 + 1u) | (b2 << 8);
    *(volatile uint16_t *)(uintptr_t)(d + 8u) = (uint16_t)v;
    uint32_t v2 = *(volatile uint8_t *)(uintptr_t)(s2 + 9u)
        | (*(volatile uint8_t *)(uintptr_t)(s2 + 10u) << 8);
    *(volatile uint16_t *)(uintptr_t)(d + 10u) = (uint16_t)v2;
    uint32_t t = ext_0823d38c(a0, b2, v, v2);
    *(volatile uint16_t *)(uintptr_t)(0x14239D1Cu + 36u) = (uint16_t)t;
    *(volatile uint32_t *)(_frame + 1008)
        = *(volatile uint16_t *)(uintptr_t)(d + 112u);
    *(volatile uint32_t *)(_frame + 1004)
        = *(volatile uint16_t *)(uintptr_t)(d + 110u);
    *(volatile uint32_t *)(_frame + 1000)
        = *(volatile uint16_t *)(uintptr_t)(d + 106u);
    *(volatile uint32_t *)(_frame + 996)
        = *(volatile uint16_t *)(uintptr_t)(d + 104u);
    *(volatile uint32_t *)(_frame + 992)
        = *(volatile uint16_t *)(uintptr_t)(d + 10u);
    *(volatile uint32_t *)(_frame + 988)
        = *(volatile uint16_t *)(uintptr_t)(d + 8u);
    *(volatile uint32_t *)(_frame + 984)
        = *(volatile uint16_t *)(uintptr_t)(d + 4u);
    ext_08309260(0x08339238u, 0x0609D2D2u, 8u,
                 *(volatile uint16_t *)(uintptr_t)d);
    return 0;
}
