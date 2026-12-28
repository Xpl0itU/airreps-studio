/*
 * app_fn_0822F010 -- S865 stock function at 0x0822f010.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record built at
 * frame + 984 is passed by pointer to the case-3 callee,
 * which writes its words at +1000 and +1004 that the code
 * then reloads, so the render's zeroing prelude stays;
 * the dead saves are dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08238cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08238d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822f010(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t a1d = (a1 != 0) ? *(volatile uint32_t *)(uintptr_t)a1 : a1;
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 2);
    *(volatile uint32_t *)(_frame + 984) = b2;
    *(volatile uint32_t *)(_frame + 988) = a0;
    *(volatile uint32_t *)(_frame + 992) = a1d;
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 1);
    uint32_t t = ext_08309260(0x08339190u, 0x06091E56u, 4u, b1);
    if (a0 > 6u)
        return t;
    switch (a0) {
    case 0:
    case 6:
        *(volatile uint8_t *)(uintptr_t)0x14235508u = 1u;
        return t;
    case 2:
        *(volatile uint8_t *)(uintptr_t)0x14235509u = 1u;
        return t;
    case 3: {
        uint32_t sb = (uint32_t)(int32_t)(*(volatile int8_t *)(uintptr_t)a2);
        ext_08238cfc(sb, (uint32_t)(uintptr_t)(_frame + 1000),
                     (uint32_t)(uintptr_t)(_frame + 1004), b1);
        uint32_t w20 = *(volatile uint32_t *)(_frame + 1004);
        *(volatile uint32_t *)(_frame + 984) = w20;
        uint32_t w16 = *(volatile uint32_t *)(_frame + 1000);
        ext_08309260(0x08339190u, 0x06091ECDu, 2u, w16);
        w20 = *(volatile uint32_t *)(_frame + 1004);
        sb = (uint32_t)(int32_t)(*(volatile int8_t *)(uintptr_t)a2);
        return ext_08238d40(sb, w20, 2u, w16);
    }
    default:
        return t;
    }
}
