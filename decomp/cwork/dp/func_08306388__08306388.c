/*
 * func_08306388 — S865 CM4 image, flash 0x08306388, 78 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08306388  push {r1, r2, r3}
 *   0x0830638a  push {r4, lr}
 *   0x0830638c  sub sp, #0x7c
 *   0x0830638e  add r4, sp, #0x84
 *   0x08306390  mov.w r1, #0x204
 *   0x08306394  ldr r2, [r4], #4
 *   0x08306398  str r2, [sp, #4]
 *   0x0830639a  strh.w r1, [sp, #0x1c]
 *   0x0830639e  str r0, [sp, #0x10]
 *   0x083063a0  str r0, [sp, #0x20]
 *   0x083063a2  bl #0x81cb184
 *   0x083063a6  ldr r3, [pc, #0x30]
 *   0x083063a8  str r0, [sp, #0x14]
 *   0x083063aa  str r0, [sp, #0x24]
 *   0x083063ac  str r3, [sp, #0x34]
 *   0x083063ae  ldr r0, [pc, #0x2c]
 *   0x083063b0  ldr r2, [sp, #4]
 *   0x083063b2  ldr r0, [r0]
 *   0x083063b4  str r4, [sp, #0xc]
 *   0x083063b6  movs r3, #0
 *   0x083063b8  str r3, [sp, #0x44]
 *   0x083063ba  str r3, [sp, #0x58]
 *   0x083063bc  movw r3, #0xffff
 *   0x083063c0  strh.w r3, [sp, #0x1e]
 *   0x083063c4  add r1, sp, #0x10
 *   0x083063c6  mov r3, r4
 *   0x083063c8  bl #0x83084d4
 *   0x083063cc  add sp, #0x7c
 *   0x083063ce  pop.w {r4, lr}
 *   0x083063d2  add sp, #0xc
 *   0x083063d4  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083084d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08306388(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08306388;
L08306388:
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = lr_;
    r4 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000084u;
    r1 = 0x00000204u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 4;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r2;
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x083063E1u;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r0 = 0x14208D8Cu;
    r2 = *(volatile uint32_t *)((_frame + 884));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r4;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0xFFFFu;
    *(volatile uint16_t *)((_frame + 910)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000010u;
    r3 = r4;
    r0 = ext_083084d4(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    lr_ = *(uint32_t *)(_frame + 1008);
    return r0;
    return r0;
}
