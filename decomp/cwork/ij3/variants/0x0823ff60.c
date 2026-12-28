/*
 * app_fn_0823FF60 -- S865 stock function at 0x0823ff60.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the second call receives
 * _frame + 988 and the word there is read back for the
 * final call. The list walk's match test call takes the
 * previous iteration's loaded fields as its second/third
 * arguments after the first match, tracked here as c2/c3
 * exactly as the render's registers flow; the final call's
 * arguments likewise depend on whether the log call ran
 * (the w36/head XOR), tracked as f1/f2/f3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309cb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ff60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t key = ext_08309b70(a0, a1, a2, a3);
    ext_08309cb0((uint32_t)(uintptr_t)(_frame + 988), a1, a2, a3);
    uint32_t node = *(volatile uint32_t *)(uintptr_t)a0;
    uint32_t cnt = 0, flag = 0, last = 0;
    uint32_t c1 = a1, c2 = a2, c3 = a3;
    while (node != 0) {
        uint32_t w36 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)node
                                              + 36);
        c1 = w36;
        uint32_t t = ext_083096d0(key, w36, c2, c3);
        if (t == 0)
            break;
        uint32_t end = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
        c3 = end;
        cnt += 1u;
        if (end == a0 || end == node + 0x20u)
            flag = 1;
        c2 = node + 0x20u;
        last = node;
        node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 32);
    }
    if (cnt != 0) {
        uint32_t d = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36)
                     - cnt;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36) = d;
        *(volatile uint32_t *)(uintptr_t)a0 = node;
        if (flag != 0)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a0;
        if (last != 0)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)last + 32) = 0u;
    }
    uint32_t w36b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36);
    uint32_t headb = *(volatile uint32_t *)(uintptr_t)a0;
    uint32_t f1 = c1, f2 = w36b, f3 = headb;
    if ((w36b != 0) != (headb != 0)) {
        ext_08267e20(0x060A0B4Eu + 0x58u, 0x060A0B4Eu, 0x55u, headb);
        f1 = 0x060A0B4Eu;
        f2 = 0x55u;
        f3 = headb;
    }
    uint32_t fw = *(volatile uint32_t *)(_frame + 988);
    ext_0830a280(fw, f1, f2, f3);
    return cnt;
}
