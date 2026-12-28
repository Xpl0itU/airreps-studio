/*
 * app_fn_08218D80 -- S865 stock function at 0x08218d80.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame cells at _frame + 1000 are the log
 * call's stack-passed payload, written immediately
 * before the call, so the frame and its stores
 * stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08218d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t b127 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 127);
    uint32_t b124 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 124);
    uint32_t b125 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 125);
    uint32_t code;
    if (b127 == 0x44u) code = 0x46u;
    else if (b127 == 0x46u) code = 0x44u;
    else if (b124 == 1u) code = 0x46u;
    else if ((b124 & 0xFDu) == 0) code = 0x44u;
    else {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 124);
        if (h == 0x1FFu) code = 0x46u;
        else if (h == 0xFFu) code = 0x44u;
        else if (b124 >= 5u) code = 0;
        else if (b125 == 1u) code = 0x46u;
        else code = (b125 == 0) ? 0x44u : 0u;
    }
    *(volatile uint32_t *)(_frame + 1004) = b124;
    *(volatile uint32_t *)(_frame + 1008) = b125;
    *(volatile uint32_t *)(_frame + 1000) = b127;
    ext_08309260(0x08339484u, 0x0607BFE2u, 4u, code);
    return code;
}
