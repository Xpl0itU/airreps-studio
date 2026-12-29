/*
 * app_fn_08264E64 -- S865 stock function at 0x08264e64.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: callees receive a pointer
 * below the frame (_frame - 16) and the render stores two
 * state words into frame slots on different paths; those
 * stores are transcribed verbatim rather than modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f174c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08264e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t arg1 = 0x0830B160u, arg2 = 0x408u, arg3 = a3;
    ext_08309de0((uint32_t)(uintptr_t)(_frame + -16), arg1, arg2, arg3);
    arg3 = 0x80u;
    *(volatile uint32_t *)(_frame + 1012) = 0x80u;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 16) == 2u) {
        uint32_t w0 = *(volatile uint32_t *)(uintptr_t)a0;
        uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
        arg1 = 0x08329557u;
        arg2 = 6u;
        arg3 = w0;
        uint32_t r = ext_083056a8(w8 + 1u + w0, arg1, arg2, arg3);
        if (r == 0)
            r = ext_081f174c(r, arg1, arg2, arg3);
        if (r == 0) {
            arg3 = 0x40u;
            *(volatile uint32_t *)(_frame + 1012) = 0x40u;
        }
    }
    uint32_t h = ext_081cb184((uint32_t)(uintptr_t)(_frame + -16),
                              arg1, arg2, arg3);
    *(volatile uint16_t *)(_frame + 1008) = (uint16_t)h;
    ext_0822b1f4((uint32_t)(uintptr_t)(_frame + -16), arg1, arg2, arg3);
    return 0;
}
