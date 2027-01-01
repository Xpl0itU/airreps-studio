/*
 * app_fn_081D4440 -- S865 stock function at 0x081d4440.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's one frame store
 * (the first call's result at _frame + 1000) is never read
 * back and no frame pointer escapes, so the frame is
 * dropped. The (a0 - 3) > 1 test is the render's unsigned
 * two-step subtraction check.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d341c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d3af4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d3c24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d40b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd85c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d4440(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_081d341c(a0, a1, a2, a3);
    uint32_t ret = ext_08309260(0x08339318u, 0x06007AE0u, 2u, a0);
    if (a0 == 5) {
        if (*(volatile uint8_t *)(uintptr_t)0x14209B0Au == 0)
            return ret;
        uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)
                                             0x14209E70u + 4);
        if (hw == 0)
            return ret;
        ret = ext_081d40b0(0u, 0x06007AE0u, 2u, hw);
        if (v != 0)
            return ret;
        uint32_t t = ext_0830a300(0x08339318u, 0x06007B29u, v, hw);
        /* P1-L5A: stock exits by tail call to 0x81dd85c
         * with r0 = the 0x830a300 result, r1 = 0x06007B29,
         * r2 = v, r3 = hw (all dead at the target). */
        return ext_081dd85c(t, 0x06007B29u, v, hw);
    }
    uint32_t d = a0 - 3u;
    if (d > 1u) {
        ext_081d4004(a0, 0x06007AE0u, 2u, d - 1u);
        ext_081d3af4(a0, 0x06007AE0u, 2u, d - 1u);
        ret = ext_081d3c24(a0, 0x06007AE0u, 2u, d - 1u);
        if (v == 0)
            return ret;
        return ext_081d40b0(1u, 0x06007AE0u, 2u, d - 1u);
    }
    if (*(volatile uint8_t *)(uintptr_t)0x14209B0Au == 0)
        return ret;
    uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x14209E70u
                                         + 4);
    if (hw == 0)
        return ret;
    return ext_081d40b0(0u, 0x06007AE0u, 2u, hw);
}
