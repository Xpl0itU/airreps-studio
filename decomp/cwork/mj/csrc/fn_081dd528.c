/*
 * app_fn_081DD528 -- S865 stock function at 0x081dd528.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the alternate path passes
 * frame + 996 to a callee and later reloads the word
 * there, and three frame words are stored for the tail
 * callees. Every path ends in the same final callee whose
 * second and third arguments are path-dependent and are
 * tracked in v1/v2. The render's sh_asr on a byte value
 * is the plain shift written out (the helper's >= 32 arm
 * yields 0 for a non-negative byte).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db7dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dc49c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dcb14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dd528(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t tbl = 0x1420A7CAu;
    uint32_t idx = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t v1 = a1;
    uint32_t v2 = a2;
    uint32_t val = *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbl + idx);
    if (val == 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbl + idx) = (uint8_t)1u;
        return ext_081cd310(
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x1420A72Cu
                                   + (idx << 2)),
            v1, v2, 0x1420A72Cu);
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbl + idx) = (uint8_t)0u;
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x1420A7CFu;
    uint32_t rec = 0x1420A77Cu;
    uint32_t ent = rec + (idx << 3);
    int path_a = 0;
    uint32_t sh = 0;
    if (flag != 0) {
        uint32_t c = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1420A75Cu + 1);
        sh = (idx < 32u) ? (c >> idx) : 0u;
        if ((int32_t)(sh << 0x1Fu) < 0)
            path_a = 1;
    }
    if (path_a) {
        v1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + (idx << 3));
        v2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)ent + 4);
        ext_081dcb14(*(volatile uint8_t *)((uint8_t *)(uintptr_t)ent + 2),
                     v1, v2, sh);
        return ext_081cd310(
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x1420A72Cu
                                   + (idx << 2)),
            v1, v2, 0x1420A72Cu);
    }
    uint32_t v3 = (flag != 0) ? sh : 0u;
    ext_08309fb0((uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u, v1, v2, v3);
    uint32_t e1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + (idx << 3));
    uint32_t e2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)ent + 4);
    uint32_t e0 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)ent + 2);
    ext_081db750(e0, e1, e2, v3);
    uint32_t g = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + (idx << 3));
    uint32_t h = *(volatile uint8_t *)((uint8_t *)(uintptr_t)ent + 2);
    uint32_t slot = *(volatile uint32_t *)(_frame + 996);
    uint32_t mult = g + (g << 2);
    mult = mult + (mult << 2);
    mult = mult << 2;
    uint32_t dst2 = 0x1420A6B4u + (h << 1);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst2 + 26) = (uint16_t)mult;
    ext_0830a390(slot, e1, dst2, mult);
    uint32_t h2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)ent + 2);
    uint32_t dst3 = 0x1420A6B4u + (h2 << 1);
    *(volatile uint32_t *)(_frame + 984) =
        (uint32_t)(int32_t)*(volatile int16_t *)((uint8_t *)(uintptr_t)dst3 + 26);
    *(volatile uint32_t *)(_frame + 980) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)ent + 4);
    *(volatile uint32_t *)(_frame + 976) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + (idx << 3));
    uint32_t res2 = ext_08309260(0x08338DBCu, 0x06010A91u, 0x00000004u, h2);
    ext_081db7dc(res2, 0x06010A91u, 0x00000004u, h2);
    v1 = 0x06010A91u;
    v2 = 0x00000004u;
    uint32_t c2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1420A390u + 8);
    uint32_t sh2 = (idx < 32u) ? (c2 >> idx) : 0u;
    if ((int32_t)(sh2 << 0x1Fu) < 0) {
        uint32_t b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1420A390u
                                            + idx + 9);
        if (b9 != 0)
            ext_081dc49c(idx, v1, sh2, b9);
        v2 = sh2;
    }
    return ext_081cd310(
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x1420A72Cu + (idx << 2)),
        v1, v2, 0x1420A72Cu);
}
