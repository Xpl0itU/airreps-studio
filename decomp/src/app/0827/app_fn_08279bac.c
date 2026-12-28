/*
 * app_fn_08279BAC -- S865 stock function at 0x08279bac.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained: the
 * +1000/+1004 slots carry the (pointer, length) pair
 * across the ext_08287d4c call and the +992 slot takes
 * the masked length. Null arguments log through
 * ext_081fc7fc (ids 0xC1/0xC2/0xC3). When the +2 halfword
 * of a1 is 4, 5 or 6 it returns a0 directly; otherwise it
 * submits (a1 + 4, a2 - 4) through ext_08287d4c and, on
 * success, stores the masked length and runs
 * ext_0827e674 on the record's +4 halfword, returning
 * its result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827e674(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08279bac(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = rec;
    *(uint32_t *)(_frame + 996) = arg1;
    *(uint32_t *)(_frame + 1000) = arg2;
    *(uint32_t *)(_frame + 1004) = arg3;

    if (rec == 0)
        ext_081fc7fc(rec, 0x060D937Cu + 0x4Du, 0x060D937Cu, 0xC1u);
    if (arg1 == 0)
        ext_081fc7fc(arg1, 0x060D93E3u + 0x4Du, 0x060D93E3u, 0xC2u);
    if (arg2 == 0)
        ext_081fc7fc(arg2, 0x060D9448u + 0x4Du, 0x060D9448u, 0xC3u);
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(arg1 + 2);
    if (hw == 5u || hw == 6u || hw == 4u)
        return rec;
    *(uint32_t *)(_frame + 1000) = arg1 + 4;
    *(uint32_t *)(_frame + 1004) = arg2 - 4;
    uint32_t v = ext_08287d4c(rec, arg1 + 4, arg2 - 4, hw);
    uint32_t p = *(uint32_t *)(_frame + 1000);
    uint32_t d = *(uint32_t *)(_frame + 1004);
    if (v == 0)
        return v;
    *(uint32_t *)(_frame + 992) = d & 0xFFFFu;
    return ext_0827e674(*(volatile uint16_t *)(uintptr_t)(rec + 4), 0,
                        *(volatile uint16_t *)(uintptr_t)(arg1 + 2), p);
}
