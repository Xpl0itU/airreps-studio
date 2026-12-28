/*
 * app_fn_081D3DA8 -- S865 stock function at 0x081d3da8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1000 store, as the render
 * performs them. An entry value above 0x28 returns the
 * constant 0x08339318 (the render sets up a log call
 * there but returns before making it). Otherwise it
 * stores a0 / 10 at 0x14209EEE, runs ext_081d3334 /
 * ext_081d3d68 / ext_081d1588 (twice), and returns the
 * ext_08309260 log result with the quotient.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d3334(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d3d68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d3da8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;

    if (arg0 > 0x28u)
        return 0x08339318u;
    uint32_t q = arg0 / 10u;
    *(volatile uint16_t *)(uintptr_t)0x14209EEEu = (uint16_t)q;
    uint32_t v = ext_081d3334(arg0, arg1, arg0 - 0x28u, arg0);
    ext_081d3d68(1, arg1, arg0 - 0x28u, arg0);
    ext_081d1588(0x318u, 0x3FFu, 0, v);
    ext_081d1588(0x318u, 1, 0xFu, 1);
    *(uint32_t *)(_frame + 1000) = v;
    return ext_08309260(0x08339318u, 0x06007556u, 2, q);
}
