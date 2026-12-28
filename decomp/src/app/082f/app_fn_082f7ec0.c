/*
 * app_fn_082F7EC0 -- S865 stock function at 0x082f7ec0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the record at _frame + 984
 * is passed to callees by pointer and its fields are read
 * back between calls, in the render's order. The clamp is
 * the render's IT arm: a halfword of at most 0x63 is
 * replaced by 0x64 before the store through a1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082357e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f7ec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 992) = 8u;
    uint32_t t = ext_082357ec(0xE1F1u,
                              (uint32_t)(uintptr_t)(_frame + 984) + 0xCu,
                              a2, 8u);
    uint32_t f996 = *(volatile uint32_t *)(_frame + 996);
    if (t != 0 || f996 == 0) {
        *(volatile uint32_t *)(_frame + 984) = f996;
        ext_08235958(0u, 0x06095ED8u, 2u, t);
    }
    uint32_t lo = *(volatile uint32_t *)(_frame + 992);
    uint32_t hi = *(volatile uint32_t *)(_frame + 996);
    if (hi != lo) {
        *(volatile uint32_t *)(_frame + 984) = lo;
        ext_08235958(0u, 0x06095E76u, 2u, hi);
    }
    uint32_t u = ext_082357e4(0xE1F1u,
                              (uint32_t)(uintptr_t)(_frame + 984) + 0x10u,
                              (uint32_t)(uintptr_t)(_frame + 984) + 8u, hi);
    if (u != 0)
        return ext_08235958(0u, 0x06095E11u, 1u, u);
    if (a0 != 0) {
        uint32_t fw = *(volatile uint32_t *)(_frame + 1000);
        *(volatile uint32_t *)(uintptr_t)a0 = fw;
    }
    if (a1 == 0)
        return 0;
    uint32_t hw = *(volatile uint16_t *)(_frame + 1004);
    if (hw <= 0x63u)
        hw = 0x64u;
    *(volatile uint16_t *)(uintptr_t)a1 = (uint16_t)hw;
    return 0;
}
