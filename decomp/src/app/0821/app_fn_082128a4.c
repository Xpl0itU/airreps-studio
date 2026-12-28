/*
 * app_fn_082128A4 -- S865 stock function at 0x082128a4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the record at _frame + 968
 * is passed to callees by pointer. The bit test is the
 * render's sh_lsl(halfword, 29) sign test, i.e. bit 2 of
 * the halfword at obj + 14.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211f48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082124a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082128a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t fp984 = (uint32_t)(uintptr_t)(_frame + 968) + 0x10u;
    if (ext_08211f48(fp984, a1, a2, a3) == 0)
        return 0;
    uint32_t obj = ext_082114b8(fp984, a1, a2, a3);
    if (obj == 0)
        return 0;
    uint32_t t3 = ext_082124a4(0xFF0u, a1, a2, a3);
    if (t3 != 0)
        return t3;
    uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 14);
    if ((hw & 4u) == 0)
        return 0;
    uint32_t fp972 = (uint32_t)(uintptr_t)(_frame + 968) + 4u;
    ext_083062e0(fp972, 0xCu, 0x08310E5Au, a0);
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 4);
    uint32_t u = ext_0820e4b2(fp972, 0xCu, 0x08310E5Au, a0);
    ext_08288c94(w4, fp972, u & 0xFFFFu, a0);
    uint32_t t6 = ext_081fcb20(0x88010029u, fp972, u & 0xFFFFu, a0);
    if (t6 != 0)
        t6 = ext_081fce0c(0x88010029u, fp972, u & 0xFFFFu, a0);
    if (a0 == 0)
        return t6;
    return ext_081fcd20(0x88010029u, obj, 0x3E8u, 0x082121A5u);
}
