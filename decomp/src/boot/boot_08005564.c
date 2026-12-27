/*
 * boot_08005564 — boot region, flash 0x08005564, entry of shared-body
 * unit span [0x08005564, 0x08005658).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005564  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x08005568  movs r4, #0
 *   0x0800556a  sub sp, #0x4c
 *   0x0800556c  mov r8, r1
 *   0x0800556e  mov sb, r0
 *   0x08005570  mov r6, r2
 *   0x08005572  mov r1, r4
 *   0x08005574  movs r2, #0x1c
 *   0x08005576  add r0, sp, #0xc
 *   0x08005578  str r4, [sp, #8]
 *   0x0800557a  bl #0x8008b38
 *   0x0800557e  ldr r1, [pc, #0xcc]
 *   0x08005580  str r6, [sp]
 *   0x08005582  mov r3, r8
 *   0x08005584  mov r2, sb
 *   0x08005586  mov r0, r4
 *   0x08005588  bl #0x80045e0
 *   0x0800558c  cmp.w r8, #0
 *   0x08005590  beq #0x8005642
 *   0x08005592  cmp r6, #0x20
 *   0x08005594  bhi #0x8005642
 *   0x08005596  mov r2, r6
 *   0x08005598  add r1, sp, #8
 *   0x0800559a  mov r0, sb
 *   0x0800559c  bl #0x8004a9c
 *   0x080055a0  mov r5, r0
 *   0x080055a2  cmp r0, #0
 *   0x080055a4  bne #0x800562e
 *   0x080055a6  ldr r1, [pc, #0xa8]
 *   0x080055a8  str r6, [sp]
 *   0x080055aa  add r2, sp, #8
 *   0x080055ac  mov r3, r8
 *   0x080055ae  bl #0x80045e0
 *   0x080055b2  mov r2, r6
 *   0x080055b4  mov r1, r8
 *   0x080055b6  add r0, sp, #8
 *   0x080055b8  bl #0x8008b00
 *   0x080055bc  cmp r0, #0
 *   0x080055be  beq #0x800562e
 *   0x080055c0  mov r0, sb
 *   0x080055c2  bl #0x8003230
 *   0x080055c6  mov r4, r0
 *   0x080055c8  cmp r0, #0
 *   0x080055ca  beq #0x8005646
 *   0x080055cc  ldrh r3, [r0, #4]
 *   0x080055ce  ldr r7, [r0]
 *   0x080055d0  cbz r3, #0x80055d4
 *   0x080055d2  add r7, r6
 *   0x080055d4  mov r2, r6
 *   0x080055d6  mov r1, r7
 *   0x080055d8  mov r0, sb
 *   0x080055da  bl #0x8004a00
 *   0x080055de  mov r5, r0
 *   0x080055e0  cbnz r0, #0x800562e
 *   0x080055e2  ldrb r3, [r4, #6]
 *   0x080055e4  cbnz r3, #0x800560c
 *   0x080055e6  mov r1, r8
 *   0x080055e8  mov r2, r6
 *   0x080055ea  mov r0, r7
 *   0x080055ec  bl #0x80053bc
 *   0x080055f0  ldr r1, [pc, #0x60]
 *   0x080055f2  mov r8, r0
 *   0x080055f4  mov r2, r0
 *   0x080055f6  mov r0, r5
 *   0x080055f8  bl #0x80045e0
 *   0x080055fc  cmp.w r8, #0
 *   0x08005600  bne #0x800560c
 *   0x08005602  ldrh r3, [r4, #4]
 *   0x08005604  str r7, [r4]
 *   0x08005606  adds r3, #1
 *   0x08005608  strh r3, [r4, #4]
 *   0x0800560a  b #0x800562e
 *   0x0800560c  movs r1, #0
 *   0x0800560e  movs r2, #0x1c
 *   0x08005610  add r0, sp, #0x2c
 *   0x08005612  str r1, [sp, #0x28]
 *   0x08005614  bl #0x8008b38
 *   0x08005618  ldrb r3, [r4, #6]
 *   0x0800561a  cbnz r3, #0x8005626
 *   0x0800561c  mov r2, r6
 *   0x0800561e  add r1, sp, #0x28
 *   0x08005620  mov r0, r7
 *   0x08005622  bl #0x8004104
 *   0x08005626  add r3, sp, #0x28
 *   0x08005628  movs r2, #0
 *   0x0800562a  cmp r6, r2
 *   0x0800562c  bgt #0x8005636
 *   0x0800562e  mov r0, r5
 *   0x08005630  add sp, #0x4c
 *   0x08005632  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08005636  ldrb r1, [r3], #1
 *   0x0800563a  cmp r1, #0xff
 *   0x0800563c  bne #0x8005602
 *   0x0800563e  adds r2, #1
 *   0x08005640  b #0x800562a
 *   0x08005642  movs r5, #0x14
 *   0x08005644  b #0x800562e
 *   0x08005646  movs r5, #0x12
 *   0x08005648  b #0x800562e
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080053bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005564"), used))
uint32_t boot_08005564(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08005564;
L08005564:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r1;
    r9 = r0;
    r6 = r2;
    r1 = r4;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r1 = 0x040061EAu;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r3 = r8;
    r2 = r9;
    r0 = r4;
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005642;
L08005592:
    { int64_t _d = (int64_t)(r6) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000020u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005642;
L08005596:
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r0 = r9;
    r0 = ext_08004a9c(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800562e;
L080055a6:
    r1 = 0x040062E9u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r3 = r8;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r2 = r6;
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r0 = ext_08008b00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800562e;
L080055c0:
    r0 = r9;
    r0 = ext_08003230(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005646;
L080055cc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 == 0) goto L080055d4;
L080055d2:
    r7 = r7 + r6;
L080055d4:
    r2 = r6;
    r1 = r7;
    r0 = r9;
    r0 = ext_08004a00(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0800562e;
L080055e2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    if (r3 != 0) goto L0800560c;
L080055e6:
    r1 = r8;
    r2 = r6;
    r0 = r7;
    r0 = ext_080053bc(r0, r1, r2, r3);
    r1 = 0x04006314u;
    r8 = r0;
    r2 = r0;
    r0 = r5;
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800560c;
L08005602:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    goto L0800562e;
L0800560c:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    if (r3 != 0) goto L08005626;
L0800561c:
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = r7;
    r0 = ext_08004104(r0, r1, r2, r3);
L08005626:
    r3 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800562a:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08005636;
L0800562e:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005636:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 1;
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005602;
L0800563e:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0800562a;
L08005642:
    r5 = 0x00000014u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800562e;
L08005646:
    r5 = 0x00000012u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800562e;
    return r0;
}
