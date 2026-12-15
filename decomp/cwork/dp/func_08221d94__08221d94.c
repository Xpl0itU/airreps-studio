/*
 * func_08221d94 — S865 CM4 image, flash 0x08221D94, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08221d94  push {r0, r1, r2, r4, r5, lr}
 *   0x08221d96  ldr r5, [pc, #0x20]
 *   0x08221d98  ldr r1, [pc, #0x20]
 *   0x08221d9a  ldrb r3, [r5, #0x1d]
 *   0x08221d9c  str r3, [sp, #4]
 *   0x08221d9e  ldr r3, [pc, #0x20]
 *   0x08221da0  ldrb.w r3, [r3, #0x27]
 *   0x08221da4  str r3, [sp]
 *   0x08221da6  mov r4, r0
 *   0x08221da8  mov r3, r0
 *   0x08221daa  movs r2, #3
 *   0x08221dac  ldr r0, [pc, #0x14]
 *   0x08221dae  bl #0x8309260
 *   0x08221db2  strb r4, [r5, #0x1d]
 *   0x08221db4  add sp, #0xc
 *   0x08221db6  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08221d94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08221d94;
L08221d94:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14234842u;
    r1 = 0x06085740u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r3 = 0x14234812u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 39));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29)) = (uint8_t)r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
