/*
 * func_08283348 — S865 CM4 image, flash 0x08283348, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08283348  push {r0, r1, r2, lr}
 *   0x0828334a  add r0, sp, #4
 *   0x0828334c  bl #0x81fc7c0
 *   0x08283350  ldr r2, [pc, #0x18]
 *   0x08283352  ldr r0, [sp, #4]
 *   0x08283354  ldr r3, [r2]
 *   0x08283356  orr r3, r3, #2
 *   0x0828335a  str r3, [r2]
 *   0x0828335c  bl #0x81fc7c4
 *   0x08283360  movs r0, #0
 *   0x08283362  bl #0x81fca18
 *   0x08283366  add sp, #0xc
 *   0x08283368  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fca18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08283348(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08283348;
L08283348:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_081fc7c0(r0, r1, r2, r3);
    r2 = 0x142418C4u;
    r0 = *(volatile uint32_t *)((_frame + 1012));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_081fc7c4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fca18(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
