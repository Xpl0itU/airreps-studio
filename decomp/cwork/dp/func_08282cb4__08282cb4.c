/*
 * func_08282cb4 — S865 CM4 image, flash 0x08282CB4, 110 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08282cb4  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x08282cb8  mov sb, r0
 *   0x08282cba  mov r8, r1
 *   0x08282cbc  mov r6, r2
 *   0x08282cbe  mov r7, r3
 *   0x08282cc0  bl #0x8282c98
 *   0x08282cc4  mov r4, r0
 *   0x08282cc6  cbz r0, #0x8282cd0
 *   0x08282cc8  ldr r0, [pc, #0x58]
 *   0x08282cca  add sp, #0xc
 *   0x08282ccc  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08282cd0  ldr r1, [pc, #0x54]
 *   0x08282cd2  movs r2, #0x4b
 *   0x08282cd4  bl #0x82828f4
 *   0x08282cd8  mov r5, r0
 *   0x08282cda  cbz r0, #0x8282d1e
 *   0x08282cdc  bl #0x828331c
 *   0x08282ce0  strd sb, r8, [r5, #4]
 *   0x08282ce4  ldr.w r8, [pc, #0x4c]
 *   0x08282ce8  ldr r1, [pc, #0x40]
 *   0x08282cea  str r4, [r5, #0x14]
 *   0x08282cec  adds r3, r0, r6
 *   0x08282cee  strd r3, r7, [r5, #0xc]
 *   0x08282cf2  strd r0, r6, [sp]
 *   0x08282cf6  mov r2, sp
 *   0x08282cf8  mov r0, r8
 *   0x08282cfa  bl #0x8281ef2
 *   0x08282cfe  mov r7, r0
 *   0x08282d00  cmp r0, #0
 *   0x08282d02  beq #0x8282cc8
 *   0x08282d04  mov r2, r4
 *   0x08282d06  mov r1, r5
 *   0x08282d08  bl #0x8281ea4
 *   0x08282d0c  cmp r7, r8
 *   0x08282d0e  bne #0x8282d1a
 *   0x08282d10  bl #0x8283306
 *   0x08282d14  mov r0, r6
 *   0x08282d16  bl #0x82832fc
 *   0x08282d1a  mov r0, r4
 *   0x08282d1c  b #0x8282cca
 *   0x08282d1e  ldr r0, [pc, #0x10]
 *   0x08282d20  b #0x8282cca
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283306(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828331c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08282cb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08282cb4;
L08282cb4:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r0;
    r8 = r1;
    r6 = r2;
    r7 = r3;
    r0 = ext_08282c98(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08282cd0;
L08282cc8:
    r0 = 0x03FFFFF1u;
L08282cca:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08282cd0:
    r1 = 0x0832D0DEu;
    r2 = 0x0000004Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08282d1e;
L08282cdc:
    r0 = ext_0828331c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = r9;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) + 4) = r8;
    r8 = 0x142418BAu;
    r1 = 0x08282B1Du;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r4;
    { uint64_t _s = (uint64_t)(r0) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 984)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 984);
    r0 = r8;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282cc8;
L08282d04:
    r2 = r4;
    r1 = r5;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282d1a;
L08282d10:
    r0 = ext_08283306(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082832fc(r0, r1, r2, r3);
L08282d1a:
    r0 = r4;
    goto L08282cca;
L08282d1e:
    r0 = 0x03FFFFF2u;
    goto L08282cca;
    return r0;
}
