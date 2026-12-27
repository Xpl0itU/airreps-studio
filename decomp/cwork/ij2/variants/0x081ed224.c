/*
 * app_fn_081ED224 -- S865 stock function at 0x081ed224.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the struct at
 * _frame + 936 is built field by field and passed
 * to the calls by pointer offsets, so the frame
 * and its stores stay. Argument registers are
 * tracked explicitly (r3v) where calls leave
 * values in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebeb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec3e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec54c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ed224(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t fb = (uint32_t)(uintptr_t)(_frame + 936);
    ext_082665c0(fb + 8u, 0u, 0x1Cu, a3);
    ext_082665c0(fb + 0x24u, 0u, 0x24u, a3);
    uint32_t code, r3v;
    if (a0 > 3u) {
        code = 3; r3v = 0;
        goto tail;
    }
    {
        uint32_t t = ext_081ebeb8(a0, 0u, 0x24u, a3);
        uint32_t fld = 0;
        int have_fld = 0;
        if (t != 0) {
            fld = *(volatile uint32_t *)((uint8_t *)(uintptr_t)t + 4);
            have_fld = 1;
            if (fld == 2u) {
                code = 3; r3v = 0;
                goto tail;
            }
            ext_081ec54c(a0, 0u, 0x24u, fld);
        }
        r3v = have_fld ? fld : a3;
    }
    ext_082665c0(fb + 8u, 0u, 0x1Cu, r3v);
    *(volatile uint8_t *)(_frame + 944) = (uint8_t)a0;
    *(volatile uint32_t *)(_frame + 948) = 2u;
    *(volatile uint32_t *)(_frame + 964) = 0x081ED1A9u;
    {
        uint32_t u = ext_081ec274(fb + 8u, 0u, 0x1Cu, 0x081ED1A9u);
        if (u == 0) {
            ext_082665c0(fb + 0x24u, u, 0x24u, 0x081ED1A9u);
            *(volatile uint32_t *)(_frame + 1000) = 0x081ED1F9u;
            *(volatile uint32_t *)(_frame + 976) = 2u;
            *(volatile uint32_t *)(_frame + 980) = u;
            *(volatile uint8_t *)(_frame + 972) = (uint8_t)a0;
            ext_081ec3e8(fb + 0x24u, 0u, 0x24u, 0x081ED1F9u);
            code = 2; r3v = 2;
        } else {
            code = 2; r3v = 1;
        }
    }
tail:
    *(volatile uint32_t *)(_frame + 936) = a0;
    *(volatile uint32_t *)(_frame + 940) = code;
    ext_08309260(0x083393DCu, 0x06021696u, 3u, r3v);
    return code;
}
