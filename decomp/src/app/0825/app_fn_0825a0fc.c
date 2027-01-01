/*
 * app_fn_0825A0FC -- S865 stock function at 0x0825a0fc.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a descriptor is
 * built at _frame + 992 and passed by pointer, so
 * the frame and its stores stay. The argument
 * register r3 is tracked explicitly (r3v).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08259cc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259ef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825a0fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    const uint32_t s = 0x0830ACCAu;
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)s;
    uint32_t w1 = *(volatile uint32_t *)(uintptr_t)(s + 4u);
    *(volatile uint32_t *)(_frame + 996) = w0;
    *(volatile uint32_t *)(_frame + 1000) = w1;
    uint32_t dst = (uint32_t)(uintptr_t)(_frame + 992) + 4u;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)(s + 8u);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(s + 10u);
    *(volatile uint16_t *)(_frame + 1004) = (uint16_t)h;
    *(volatile uint8_t *)(_frame + 1006) = (uint8_t)b;
    *(volatile uint8_t *)(_frame + 1003) = (uint8_t)a1;
    uint32_t r3v = (uint32_t)(uintptr_t)(_frame + 992) + 0x0Cu;
    uint32_t v = ext_0825f03c(w0, h, b, r3v);
    if (v == 1u && a1 == 1u) {
        uint32_t t = ext_08259cc0(a0, h, b, r3v);
        if (t == 1u) {
            r3v = 3u;
            *(volatile uint8_t *)(_frame + 1003) = 3u;
        }
    }
    uint32_t res = ext_08259ef4(a0, (uint32_t)(uintptr_t)(_frame + 992) + 4u,
                                0x0Bu, r3v);
    /* volatile reload after the call: the frame must stay live
       across it or GCC sibling-calls it, and the callee reads
       the descriptor built in this frame (OZ P1-L; same form
       as OZ P1-H). */
    (void)*(volatile uint32_t *)(_frame + 996);
    return res;
}
