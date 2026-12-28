/*
 * app_fn_082C2D58 -- S865 stock function at 0x082c2d58.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the byte at _frame + 1024 (past the zeroed half) is
 * read verbatim, as the render reads it. When the state
 * byte at 0x14242EC8 + 8 is set it returns 2. Otherwise
 * it opens through ext_082d189e / ext_082d18d0, returns 1
 * when the +12 word is zero or the ext_0829bba0 lookup
 * (signed byte at 0x142422A4 + 28) misses (running
 * ext_082d1942 first), else it stamps the record (entry
 * bytes at +0/+1, the frame byte at +2, zero at +20),
 * submits through ext_08309de0, sets the state byte and
 * returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829bba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d189e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d18d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c2d58(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t base = 0x14242EC8u;
    uint32_t state = *(volatile uint8_t *)(uintptr_t)(base + 8);
    if (state != 0)
        return 2;
    uint32_t v = ext_082d189e(0xFFu, state, arg2, arg3);
    v = ext_082d18d0(v, arg3 * 0x500u, base + 0xCu, arg3);
    if (*(volatile uint32_t *)(uintptr_t)(base + 12) == 0)
        return 1;
    int32_t sb = (int8_t)*(volatile uint8_t *)(uintptr_t)(0x142422A4u + 28);
    v = ext_0829bba0((uint32_t)sb, arg3, arg2, 0x142422A4u);
    if (v == 0) {
        ext_082d1942(base + 0xCu, arg3, arg2, 0x142422A4u);
        return 1;
    }
    uint32_t fb = *(uint8_t *)(_frame + 1024);
    *(volatile uint8_t *)(uintptr_t)(base + 2) = (uint8_t)fb;
    *(volatile uint8_t *)(uintptr_t)base = (uint8_t)arg0;
    *(volatile uint8_t *)(uintptr_t)(base + 1) = (uint8_t)arg1;
    *(volatile uint32_t *)(uintptr_t)(base + 20) = state;
    ext_08309de0(v, arg2, 3, fb);
    *(volatile uint8_t *)(uintptr_t)(base + 8) = 1;
    return state;
}
