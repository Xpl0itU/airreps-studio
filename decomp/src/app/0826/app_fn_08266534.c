/*
 * app_fn_08266534 -- S865 stock function at 0x08266534.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * (the value, one call result and a reloaded halfword at
 * _frame + 968..976) are never read back and no frame
 * pointer escapes, so the frame is dropped; the halfword
 * reload itself is kept as a volatile load. The scan
 * loop's "best" register is never updated in the body, so
 * the skip test is against the constant 0xFFFF it holds,
 * and the second argument of the per-entry call is a2 on
 * the first taken iteration and 4 afterwards, as the
 * render's r2 flows.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c358(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08266534(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    if (a0 != 4 || a1 != 0)
        return a0;
    const uint32_t G = 0x1424050Au;
    uint32_t cur = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 15);
    uint32_t v = a2 & 0xFFu;
    if (v == cur || v > 100u)
        {
        /* OZ P1-L7 fix (ASM-AUDIT-P1K6 §3.1): stock makes this
         * log call by BL (bl @0x08266556) with r3 = the stored
         * byte (ldrb r3, [r6, #0xf]) and the input byte as the
         * fifth, stack-passed argument (str r5, [sp]
         * @0x08266552), then returns. The twin dropped the
         * stack argument, and its bare return compiled to a
         * sibling call of the veneer 0x8309e10, so the RAM log
         * body ran with the entry SP. Five-argument form plus
         * the P1-H form (bind the result, volatile post-call
         * frame reload) keeps the call a true BL. */
        uint32_t _frame[4];
        _frame[0] = cur;
        uint32_t out = ext_08309e10(0x08339008u, 0x060C294Du, 2u, cur, v);
        (void)*(volatile uint32_t *)(_frame + 0);
        return out;
        }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 15) = (uint8_t)v;
    uint32_t ret = a0;
    uint32_t arg2 = a2;
    for (uint32_t i = 0; i < 5; i++) {
        uint32_t slot = G + 3u * i;
        uint32_t hw = *(volatile uint16_t *)(uintptr_t)slot;
        ret = hw;
        if (hw == 0xFFFFu)
            continue;
        uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)slot + 2);
        if (b2 == 0)
            continue;
        ext_0820c358(hw, v, arg2, b2);
        uint32_t hw2 = *(volatile uint16_t *)(uintptr_t)slot;
        /* OZ P1-L7: stock passes this log call three stack
         * arguments (str r3, [sp] and strd r5, r0, [sp, #4]
         * @0x0826658e-96): the reloaded halfword at [sp], the
         * input byte at [sp+4], the halfword at [sp+8]. */
        ret = ext_08309260(0x08339008u, 0x060C2997u, 4u, i, hw2, v, hw);
        arg2 = 4u;
    }
    return ret;
}
