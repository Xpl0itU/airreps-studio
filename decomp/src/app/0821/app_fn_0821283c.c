/*
 * app_fn_0821283C -- S865 stock function at 0x0821283c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore, flag
 * bookkeeping and the shift-helper scaffolding dropped;
 * behaviour transcribed block by block. The two shift
 * results are compared on their sign bit only and are then
 * passed on to the callee, so they are transcribed as plain
 * C shifts.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 *
 * Task OI (2026-12-31): stock's final exit is not a return:
 * after the report call it loads the same literal into r1,
 * zero-extends the report result into r2 and tail-branches
 * (pop {r4, lr}; b.w) to 0x08288c94 with r3 still holding
 * sh2 (the report call's r3, preserved by the call). The
 * render dropped that tail; restored here (NX-OA §3).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082124a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821283c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t p = ext_082124a4(0xA00u, a1, a2, a3);
    if (p == 0)
        return 0;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 14);
    uint32_t sh1 = h << 31;
    if ((int32_t)sh1 >= 0)
        return p;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 16);
    uint32_t sh2 = b << 26;
    if ((int32_t)sh2 >= 0)
        return p;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 4);
    uint32_t ret = ext_0820e4b2(0x08310E46u, a1, sh1, sh2);
    return ext_08288c94(w, 0x08310E46u, ret & 0xFFFFu, sh2);
}
