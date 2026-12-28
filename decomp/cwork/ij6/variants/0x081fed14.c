/*
 * app_fn_081FED14 -- S865 stock function at 0x081fed14.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1004 store, as the render
 * performs them. It looks the record up through
 * ext_08221b84 and logs the result through ext_08309260;
 * results 0x20 or 0x10, a null record, a zero +8 word, a
 * failed ext_081fecdc probe on +0xC, or a nonzero masked
 * OR of the +24/+28/+32 words (mask ~0x100) all return
 * the log result. Otherwise it runs ext_0827601c on the
 * +8 word and returns the closing ext_08309260 log
 * result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827601c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fed14(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = rec;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;

    uint32_t v = ext_08221b84(rec, arg1, arg2, arg3);
    uint32_t lv = ext_08309260(0x08338C50u, 0x0605F336u, 1, v);
    if (v == 0x20u || v == 0x10u)
        return lv;
    if (rec == 0)
        return lv;
    uint32_t w8 = *(volatile uint32_t *)(uintptr_t)(rec + 8);
    if (w8 == 0)
        return lv;
    if (ext_081fecdc(rec + 0xCu, 0x0605F336u, 1, w8) != 0)
        return lv;
    uint32_t m = (*(volatile uint32_t *)(uintptr_t)(rec + 32) |
                  *(volatile uint32_t *)(uintptr_t)(rec + 24) |
                  *(volatile uint32_t *)(uintptr_t)(rec + 28)) &
                 ~0x100u;
    if (m != 0)
        return lv;
    *(uint32_t *)(_frame + 1004) = m;
    uint32_t w28 = *(volatile uint32_t *)(uintptr_t)(rec + 28);
    uint32_t v3 = ext_0827601c(w8, 0x0605F336u, m, w28);
    (void)v3;
    return ext_08309260(0x08338C50u, 0x0605F37Cu,
                        *(uint32_t *)(_frame + 1004), w28);
}
