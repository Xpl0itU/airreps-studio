/*
 * func_0826c5e0 — S865 CM4 image, flash 0x0826C5E0, 116 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826c5e0  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x0826c5e2  mov r4, r0
 *   0x0826c5e4  mov r5, r1
 *   0x0826c5e6  mov r6, r2
 *   0x0826c5e8  bl #0x82832d0
 *   0x0826c5ec  mov r3, r4
 *   0x0826c5ee  ldr r1, [pc, #0x64]
 *   0x0826c5f0  ldr r0, [pc, #0x64]
 *   0x0826c5f2  movs r2, #1
 *   0x0826c5f4  bl #0x81fc2e4
 *   0x0826c5f8  ldr r3, [pc, #0x60]
 *   0x0826c5fa  strh.w r4, [sp, #8]
 *   0x0826c5fe  ldr r3, [r3]
 *   0x0826c600  strb.w r6, [sp, #0xa]
 *   0x0826c604  cmp r3, #2
 *   0x0826c606  str.w r5, [sp, #0xb]
 *   0x0826c60a  bne #0x826c62e
 *   0x0826c60c  movw r2, #0xc03
 *   0x0826c610  cmp r4, r2
 *   0x0826c612  beq #0x826c632
 *   0x0826c614  ldr r1, [pc, #0x48]
 *   0x0826c616  ldr r0, [pc, #0x40]
 *   0x0826c618  str r3, [sp]
 *   0x0826c61a  movs r2, #2
 *   0x0826c61c  mov r3, r4
 *   0x0826c61e  bl #0x81fc33c
 *   0x0826c622  bl #0x82832ec
 *   0x0826c626  ldr r4, [pc, #0x3c]
 *   0x0826c628  mov r0, r4
 *   0x0826c62a  add sp, #0x10
 *   0x0826c62c  pop {r4, r5, r6, pc}
 *   0x0826c62e  cmp r3, #0
 *   0x0826c630  beq #0x826c614
 *   0x0826c632  movw r3, #0xfc10
 *   0x0826c636  cmp r4, r3
 *   0x0826c638  bne #0x826c642
 *   0x0826c63a  cbz r5, #0x826c642
 *   0x0826c63c  ldrb r0, [r5]
 *   0x0826c63e  bl #0x8296eec
 *   0x0826c642  movs r2, #0
 *   0x0826c644  mov r1, r2
 *   0x0826c646  add r0, sp, #8
 *   0x0826c648  bl #0x826bfb0
 *   0x0826c64c  mov r4, r0
 *   0x0826c64e  bl #0x82832ec
 *   0x0826c652  b #0x826c628
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296eec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826c5e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826c5e0;
L0826c5e0:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = r4;
    r1 = 0x0604272Eu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x1424142Cu;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r6;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r5;
    if (!fZ) goto L0826c62e;
L0826c60c:
    r2 = 0x0C03u;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c632;
L0826c614:
    r1 = 0x060426E9u;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L0826c628:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826c62e:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c614;
L0826c632:
    r3 = 0xFC10u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c642;
L0826c63a:
    if (r5 == 0) goto L0826c642;
L0826c63c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08296eec(r0, r1, r2, r3);
L0826c642:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0826c628;
    return r0;
}
