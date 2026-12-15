/*
 * func_08265300 — S865 CM4 image, flash 0x08265300, 58 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08265300  push {r0, r1, r2, r4, r5, lr}
 *   0x08265302  mov r4, r0
 *   0x08265304  bl #0x82651f4
 *   0x08265308  movs r3, #0x22
 *   0x0826530a  mov r5, r0
 *   0x0826530c  add r2, sp, #4
 *   0x0826530e  mov r1, r4
 *   0x08265310  movw r0, #0x3901
 *   0x08265314  str r3, [sp, #4]
 *   0x08265316  bl #0x81e63e0
 *   0x0826531a  cbnz r0, #0x8265328
 *   0x0826531c  strb.w r0, [r4, #0x21]
 *   0x08265320  mov r0, r4
 *   0x08265322  bl #0x81cb184
 *   0x08265326  cbnz r0, #0x8265336
 *   0x08265328  ldr r2, [pc, #0x10]
 *   0x0826532a  add.w r3, r5, #8
 *   0x0826532e  movs r1, #0x22
 *   0x08265330  mov r0, r4
 *   0x08265332  bl #0x83062e0
 *   0x08265336  add sp, #0xc
 *   0x08265338  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082651f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08265300(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08265300;
L08265300:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082651f4(r0, r1, r2, r3);
    r3 = 0x00000022u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r1 = r4;
    r0 = 0x3901u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r0 != 0) goto L08265328;
L0826531c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r0;
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    if (r0 != 0) goto L08265336;
L08265328:
    r2 = 0x08329684u;
    r3 = r5 + 0x00000008u;
    r1 = 0x00000022u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
L08265336:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
