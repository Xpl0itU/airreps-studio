/*
 * func_0820cb74 — S865 CM4 image, flash 0x0820CB74, 44 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820cb74  push {r0, r1, r4, r5, r6, lr}
 *   0x0820cb76  ldr r6, [pc, #0x28]
 *   0x0820cb78  ands r6, r0
 *   0x0820cb7a  cmn.w r6, #0x7f00000
 *   0x0820cb7e  mov r5, r0
 *   0x0820cb80  bne #0x820cb9c
 *   0x0820cb82  bl #0x821a874
 *   0x0820cb86  mov r4, r0
 *   0x0820cb88  ldr r1, [pc, #0x18]
 *   0x0820cb8a  ldr r0, [pc, #0x1c]
 *   0x0820cb8c  str r6, [sp]
 *   0x0820cb8e  mov r3, r5
 *   0x0820cb90  movs r2, #2
 *   0x0820cb92  bl #0x8309260
 *   0x0820cb96  mov r0, r4
 *   0x0820cb98  add sp, #8
 *   0x0820cb9a  pop {r4, r5, r6, pc}
 *   0x0820cb9c  movs r4, #0
 *   0x0820cb9e  b #0x820cb88
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a874(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0820cb74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820cb74;
L0820cb74:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0xF8F00000u;
    r6 = (r6 & r0);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x07F00000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x07F00000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L0820cb9c;
L0820cb82:
    r0 = ext_0821a874(r0, r1, r2, r3);
    r4 = r0;
L0820cb88:
    r1 = 0x060713EDu;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r6;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820cb9c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820cb88;
    return r0;
}
