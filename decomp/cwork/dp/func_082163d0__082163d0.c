/*
 * func_082163d0 — S865 CM4 image, flash 0x082163D0, 92 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082163d0  push {r0, r1, r4, r5, r6, lr}
 *   0x082163d2  bl #0x820e51c
 *   0x082163d6  bl #0x82186b0
 *   0x082163da  ldr r5, [r0, #4]
 *   0x082163dc  cbz r5, #0x8216426
 *   0x082163de  ldr r6, [r5, #0xc]
 *   0x082163e0  ands r4, r6, #0x1020
 *   0x082163e4  bne #0x8216414
 *   0x082163e6  bic r3, r6, #0x40
 *   0x082163ea  orr r3, r3, #0x20
 *   0x082163ee  ldr r1, [pc, #0x3c]
 *   0x082163f0  str r3, [r5, #0xc]
 *   0x082163f2  mov r2, r4
 *   0x082163f4  mov r0, r5
 *   0x082163f6  bl #0x8216f7c
 *   0x082163fa  ldr r1, [pc, #0x34]
 *   0x082163fc  ldr r0, [pc, #0x34]
 *   0x082163fe  mov r3, r5
 *   0x08216400  movs r2, #3
 *   0x08216402  strd r6, r4, [sp]
 *   0x08216406  bl #0x8309260
 *   0x0821640a  bl #0x820e520
 *   0x0821640e  mov r0, r4
 *   0x08216410  add sp, #8
 *   0x08216412  pop {r4, r5, r6, pc}
 *   0x08216414  ands r4, r6, #0x1000
 *   0x08216418  beq #0x82163fa
 *   0x0821641a  ldr r3, [r5, #0x10]
 *   0x0821641c  ldr r4, [pc, #0x18]
 *   0x0821641e  orr r3, r3, #0x200
 *   0x08216422  str r3, [r5, #0x10]
 *   0x08216424  b #0x82163fa
 *   0x08216426  mov r6, r5
 *   0x08216428  mov r4, r5
 *   0x0821642a  b #0x82163fa
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e520(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082163d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082163d0;
L082163d0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_0820e51c(r0, r1, r2, r3);
    r0 = ext_082186b0(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r5 == 0) goto L08216426;
L082163de:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r4 = (r6 & 0x00001020u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216414;
L082163e6:
    r3 = (r6 & ~0x00000040u);
    r3 = (r3 | 0x00000020u);
    r1 = 0x3C001206u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
    r2 = r4;
    r0 = r5;
    r0 = ext_08216f7c(r0, r1, r2, r3);
L082163fa:
    r1 = 0x0607953Cu;
    r0 = 0x08339484u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1000)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820e520(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08216414:
    r4 = (r6 & 0x00001000u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082163fa;
L0821641a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r4 = 0x03FFFFF1u;
    r3 = (r3 | 0x00000200u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    goto L082163fa;
L08216426:
    r6 = r5;
    r4 = r5;
    goto L082163fa;
    return r0;
}
