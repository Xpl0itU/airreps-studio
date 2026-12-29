/*
 * app_fn_08201074 -- S865 stock function at 0x08201074.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the record at _frame + 976
 * is passed to callees by pointer. The entry test is the
 * render's unsigned two-step check ((a0 - 1) - 2 with
 * carry set and result nonzero), i.e. a0 > 3 unsigned.
 * Inside the loop the fourth argument of the per-item
 * calls is the previous iteration's masked word, tracked
 * here as arg3, exactly as the render's r3 flows.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08201074(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t G = 0x14231F4Cu;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t t = ext_08221b84(a0, a1, a2, a3);
    uint32_t w1 = *(volatile uint32_t *)(uintptr_t)G;
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)w1 + 1);
    *(volatile uint32_t *)(_frame + 980) = a0;
    *(volatile uint32_t *)(_frame + 984) = b1;
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)0x14231F50u;
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)w2;
    *(volatile uint32_t *)(_frame + 976) = b0;
    uint32_t ret = ext_08309260(0x08338C50u, 0x060610CDu, 4u, t);
    if (a0 > 3u)
        return ret;
    *(volatile uint32_t *)(_frame + 996) = 0u;
    *(volatile uint32_t *)(_frame + 1000) = 0u;
    *(volatile uint32_t *)(_frame + 1004) = 0u;
    uint32_t idx = a0 + 1u;
    uint32_t cnt = 1u;
    uint32_t arg3 = a0 - 3u;
    while (cnt != idx) {
        uint32_t u = ext_0821f59c(cnt, 0x060610CDu, 4u, arg3);
        if (u == 0)
            return 0;
        ext_0820c1e6((uint32_t)(uintptr_t)(_frame + 976) + 0x14u, u, 6u,
                     arg3);
        uint32_t w = *(volatile uint32_t *)(uintptr_t)G;
        uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 8);
        uint32_t masked = w8 & ~0x100u;
        *(volatile uint32_t *)(_frame + 1004) = masked;
        cnt += 1u;
        ret = ext_081ff8f0((uint32_t)(uintptr_t)(_frame + 976) + 0x14u, u,
                           6u, masked);
        arg3 = masked;
    }
    return ret;
}
