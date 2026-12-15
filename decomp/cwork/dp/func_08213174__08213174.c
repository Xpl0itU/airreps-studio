/*
 * func_08213174 — S865 CM4 image, flash 0x08213174, 68 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08213174  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08213176  mov r6, r0
 *   0x08213178  mov r5, r1
 *   0x0821317a  mov r4, r2
 *   0x0821317c  str r1, [sp]
 *   0x0821317e  mov r3, r2
 *   0x08213180  ldr r1, [pc, #0x34]
 *   0x08213182  ldr r0, [pc, #0x38]
 *   0x08213184  movs r2, #2
 *   0x08213186  bl #0x8309260
 *   0x0821318a  movs r3, #0
 *   0x0821318c  mov r0, r6
 *   0x0821318e  strd r3, r3, [sp, #8]
 *   0x08213192  bl #0x8295e70
 *   0x08213196  movs r2, #6
 *   0x08213198  mov r1, r0
 *   0x0821319a  add r0, sp, #8
 *   0x0821319c  strb.w r5, [sp, #0xe]
 *   0x082131a0  strb.w r4, [sp, #0xf]
 *   0x082131a4  bl #0x820e4aa
 *   0x082131a8  movs r2, #8
 *   0x082131aa  ldr r0, [pc, #0x14]
 *   0x082131ac  add.w r1, sp, r2
 *   0x082131b0  bl #0x82522c0
 *   0x082131b4  add sp, #0x10
 *   0x082131b6  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082522c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08213174(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08213174;
L08213174:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = r1;
    r4 = r2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r3 = r2;
    r1 = 0x060762ACu;
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 1000)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r3;
    r0 = ext_08295e70(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r4;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xF8122005u;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + r2;
    r0 = ext_082522c0(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
