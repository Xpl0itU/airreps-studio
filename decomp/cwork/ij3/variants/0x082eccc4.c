/*
 * app_fn_082ECCC4 -- S865 stock function at 0x082eccc4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained only for the stack-argument
 * slots at _frame + 1024..1036, which are read verbatim
 * (they hold harness-poked stack arguments, never values
 * this function stores). The render's two frame slots at
 * +976/+980 are pure locals here (no frame pointer
 * escapes): the per-item bound d and the clamped value.
 * The arithmetic shifts use the render's sh_asr semantics
 * (count masked to a byte, sign fill at 32 and above),
 * spelled out in asr32; the loop compares are the render's
 * signed (fN != fV) branches.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb59e(uint32_t, uint32_t, uint32_t, uint32_t);

static inline __attribute__((always_inline)) uint32_t
asr32(uint32_t v, uint32_t n)
{
    n &= 0xFFu;
    if (n == 0)
        return v;
    if (n < 32)
        return (uint32_t)((int32_t)v >> n);
    return (uint32_t)((int32_t)v >> 31);
}

uint32_t fn_082eccc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t p = *(volatile uint32_t *)(_frame + 1028) + (a1 << 2);
    while ((int32_t)a1 < (int32_t)a2) {
        uint32_t v = *(volatile uint32_t *)(uintptr_t)p;
        p += 4u;
        if ((int32_t)v > 0) {
            uint32_t cnt = 0;
            uint32_t s = (uint32_t)((int32_t)((1u << (v & 0xFFu)) << 16)
                                    >> 16);
            uint32_t d = s - 1u;
            for (;;) {
                uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                                                     a0 + 8);
                uint32_t idx = w8 * cnt + a1;
                uint32_t tbl = *(volatile uint32_t *)(_frame + 1024);
                int32_t hv = *(volatile int16_t *)((uint8_t *)(uintptr_t)
                                                  tbl + (idx << 1));
                uint32_t vv = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                                                    p - 4);
                uint32_t q = asr32((uint32_t)hv + 0x200u, 0xAu - vv);
                uint32_t sel = ((int32_t)s <= (int32_t)q) ? d : q;
                uint32_t g = sel & ~asr32(sel, 31u);
                uint32_t fa = *(volatile uint32_t *)(_frame + 1032);
                ext_082eb59e(fa, g, vv, d);
                uint32_t h = asr32((g << 10) + 0x200u, vv) - 0x200u;
                uint32_t w8b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                                                      a0 + 8);
                uint32_t idx2 = w8b * cnt + a1;
                uint32_t ov = *(volatile uint16_t *)((uint8_t *)(uintptr_t)
                                                     a3 + (idx2 << 1));
                *(volatile uint16_t *)((uint8_t *)(uintptr_t)a3
                                       + (idx2 << 1)) =
                    (uint16_t)(ov + (h & 0xFFFFu));
                uint32_t tbl2 = *(volatile uint32_t *)(_frame + 1024);
                uint32_t ov2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)
                                                      tbl2 + (idx2 << 1));
                *(volatile uint16_t *)((uint8_t *)(uintptr_t)tbl2
                                       + (idx2 << 1)) =
                    (uint16_t)(ov2 - h);
                cnt += 1u;
                uint32_t lim = *(volatile uint32_t *)(_frame + 1036);
                if ((int32_t)cnt >= (int32_t)lim)
                    break;
            }
        }
        a1 += 1u;
    }
    return a0;
}
