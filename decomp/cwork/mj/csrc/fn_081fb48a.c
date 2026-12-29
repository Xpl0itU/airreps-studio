/*
 * app_fn_081FB48A -- S865 stock function at 0x081fb48a.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The long call sequence is transcribed in order,
 * including the repeated store of the sign-extended byte
 * to frame + 920 before the calls the render places it
 * before. The third argument of the continuation's first
 * call differs between the two arms of the bit test and
 * is tracked in v3c.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fb1d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb302(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb374(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb3e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb402(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb43a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb462(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb482(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fb48a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t s8 = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)a3;
    uint32_t f928 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    uint32_t f948 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    uint32_t nxt = a3 + 0x00000004u;
    uint32_t v = ext_081fb302(a2, s8, a2, a3);
    if (v != 0)
        return v;
    ext_081fb482(f928, a1, a3, a3);
    ext_081fb462(f948, a0, f928, a3);
    ext_081fb482(f928, f928, a3, a3);
    ext_081fb462(a1, a1, a2, a3);
    ext_081fb482(a2, a2, a3, a3);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb402(a0, a0, a2, nxt);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb402(a2, a2, a2, nxt);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb43a(a2, a0, a2, nxt);
    ext_081fb462(a0, a0, a2, a3);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb402(a2, a0, a0, nxt);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb402(a0, a0, a2, nxt);
    uint32_t top = *(volatile uint32_t *)(uintptr_t)a0;
    uint32_t v3c;
    if ((int32_t)(top << 0x1Fu) < 0) {
        ext_081fb1d0(a0, a0, nxt, s8);
        uint32_t t = ext_081fb3e8(a0, s8, nxt, s8);
        uint32_t idx = (s8 + 0x40000000u) - 0x00000001u;
        uint32_t wv = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0
                                             + (idx << 2));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + (idx << 2)) =
            wv | (t << 31);
        v3c = idx;
    } else {
        ext_081fb3e8(a0, s8, a2, top << 0x1Fu);
        v3c = top << 0x1Fu;
    }
    ext_081fb482(a2, a0, a3, v3c);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb43a(a2, a2, f948, nxt);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb43a(a2, a2, f948, nxt);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb43a(f948, f948, a2, nxt);
    ext_081fb462(a0, a0, f948, a3);
    *(volatile uint32_t *)(_frame + 920) = s8;
    ext_081fb43a(f928, a0, f928, nxt);
    ext_081fb374(a0, a2, s8, nxt);
    ext_081fb374(a2, a1, s8, nxt);
    return ext_081fb374(a1, f928, s8, nxt);
}
