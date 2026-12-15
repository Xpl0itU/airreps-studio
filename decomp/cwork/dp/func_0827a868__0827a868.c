/*
 * func_0827a868 — S865 CM4 image, flash 0x0827A868, 20 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827a868  ldr r3, [r0, #0xc]
 *   0x0827a86a  ldrh.w r3, [r3, #0x40]
 *   0x0827a86e  ands r0, r3, #0x4000
 *   0x0827a872  itt ne
 *   0x0827a874  mvns r3, r3
 *   0x0827a876  ubfx r0, r3, #0xf, #1
 *   0x0827a87a  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0827a868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0827a868;
L0827a868:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    r0 = (r3 & 0x00004000u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = ~r3;
    }
    if (!fZ) {
        r0 = (r3 >> 15) & 0x00000001u;
    }
    return r0;
    return r0;
}
