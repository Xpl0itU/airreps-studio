/*
 * app_fn_081DEC34 -- S865 stock function at 0x081dec34.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the three words loaded
 * from the constant table are staged at frame + 1004 and
 * the selected one is reloaded from there. The return
 * value on every path is the first table word.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dec34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t tbl = 0x0830A4D8u;
    uint32_t w0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 0);
    uint32_t w1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 4);
    uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 8);
    *(volatile uint32_t *)(_frame + 1004) = w0;
    *(volatile uint32_t *)(_frame + 1008) = w1;
    *(volatile uint32_t *)(_frame + 1012) = w2;
    uint32_t dst;
    if (a0 == 1u)
        dst = 0xA2080054u;
    else if (a0 == 2u)
        dst = 0xA2080058u;
    else if (a0 != 0)
        return w0;
    else
        dst = 0xA2080050u;
    uint32_t sel = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                     ((uint32_t)(uintptr_t)(_frame + 1000) + 0x00000010u
                      + (a0 << 2)) - 12);
    *(volatile uint32_t *)(uintptr_t)dst = (a1 & 0xFFFFu) | (sel << 16);
    return w0;
}
