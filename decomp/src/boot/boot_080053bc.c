/*
 * boot_080053bc — boot region, flash 0x080053BC, entry of shared-body
 * unit span [0x080053BC, 0x08005564).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080053bc  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x080053c0  sub sp, #0x2c
 *   0x080053c2  ldr r3, [pc, #0x198]
 *   0x080053c4  str r1, [sp, #0xc]
 *   0x080053c6  mov r6, r2
 *   0x080053c8  ldrsb.w r2, [r3]
 *   0x080053cc  str r3, [sp, #0x10]
 *   0x080053ce  cmp r2, #2
 *   0x080053d0  mov r5, r0
 *   0x080053d2  bne #0x80053dc
 *   0x080053d4  add r1, sp, #0x20
 *   0x080053d6  movs r0, #1
 *   0x080053d8  bl #0x800c0e0
 *   0x080053dc  movs r3, #0
 *   0x080053de  add.w r2, sp, #0x1d
 *   0x080053e2  mov r1, r6
 *   0x080053e4  orr r0, r5, #0x8000000
 *   0x080053e8  strb.w r3, [sp, #0x1d]
 *   0x080053ec  bl #0x8004ce0
 *   0x080053f0  ldrb.w r3, [sp, #0x1d]
 *   0x080053f4  cbz r3, #0x80053f8
 *   0x080053f6  b #0x80053f6
 *   0x080053f8  ldr r4, [pc, #0x164]
 *   0x080053fa  str.w r3, [r4, #0x718]
 *   0x080053fe  ldr.w r3, [r4, #0xe4]
 *   0x08005402  bic r2, r5, #0x8000000
 *   0x08005406  cmp r2, r3
 *   0x08005408  str r2, [sp, #4]
 *   0x0800540a  mov r8, r4
 *   0x0800540c  bhs.w #0x8005554
 *   0x08005410  cmp r6, r3
 *   0x08005412  bhi.w #0x8005558
 *   0x08005416  add r2, r6
 *   0x08005418  cmp r3, r2
 *   0x0800541a  blo.w #0x8005558
 *   0x0800541e  ldrb.w r3, [r4, #0x164]
 *   0x08005422  cbz r3, #0x8005444
 *   0x08005424  movs r4, #0
 *   0x08005426  cmp r6, r4
 *   0x08005428  bhi #0x800545e
 *   0x0800542a  ldr r3, [sp, #0x10]
 *   0x0800542c  ldrsb.w r3, [r3]
 *   0x08005430  cmp r3, #2
 *   0x08005432  bne #0x800543c
 *   0x08005434  add r1, sp, #0x24
 *   0x08005436  movs r0, #1
 *   0x08005438  bl #0x800c0e0
 *   0x0800543c  movs r0, #0
 *   0x0800543e  add sp, #0x2c
 *   0x08005440  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08005444  bl #0x8003174
 *   0x08005448  ldrb.w r3, [r4, #0x164]
 *   0x0800544c  cmp r3, #0
 *   0x0800544e  bne #0x8005424
 *   0x08005450  mvn r0, #0xd
 *   0x08005454  add sp, #0x2c
 *   0x08005456  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0800545a  b.w #0x8003f98
 *   0x0800545e  ldr.w r3, [r8, #0xec]
 *   0x08005462  ldr r2, [sp, #4]
 *   0x08005464  ldr r3, [r3, #4]
 *   0x08005466  add r3, r2
 *   0x08005468  str r3, [sp, #8]
 *   0x0800546a  add.w sb, r3, r4
 *   0x0800546e  ldr r3, [sp, #0xc]
 *   0x08005470  add r0, sp, #0x24
 *   0x08005472  add.w sl, r3, r4
 *   0x08005476  bl #0x800b818
 *   0x0800547a  ldr r3, [sp, #4]
 *   0x0800547c  ldr.w r7, [r8, #0xec]
 *   0x08005480  add r3, r4
 *   0x08005482  mov r1, r3
 *   0x08005484  mov r0, r7
 *   0x08005486  str r3, [sp, #0x14]
 *   0x08005488  bl #0x800a4b4
 *   0x0800548c  ldr.w r2, [r8, #0xe8]
 *   0x08005490  mov r1, r0
 *   0x08005492  ldr.w fp, [r2, #8]
 *   0x08005496  mov r0, r7
 *   0x08005498  movs r2, #0
 *   0x0800549a  blx fp
 *   0x0800549c  ldr r0, [sp, #0x24]
 *   0x0800549e  bl #0x800b808
 *   0x080054a2  ands r2, sb, #1
 *   0x080054a6  bne #0x80054b0
 *   0x080054a8  subs r7, r6, r4
 *   0x080054aa  cmp r7, #1
 *   0x080054ac  ldr r3, [sp, #0x14]
 *   0x080054ae  bne #0x80054ca
 *   0x080054b0  ldr.w r3, [r8, #0xe8]
 *   0x080054b4  ldr.w r0, [r8, #0xec]
 *   0x080054b8  ldr r7, [r3, #0x10]
 *   0x080054ba  mov r2, sl
 *   0x080054bc  movs r3, #1
 *   0x080054be  mov r1, sb
 *   0x080054c0  blx r7
 *   0x080054c2  cmp r0, #0
 *   0x080054c4  bne #0x800554a
 *   0x080054c6  adds r4, #1
 *   0x080054c8  b #0x8005426
 *   0x080054ca  ldr.w fp, [r8, #0xec]
 *   0x080054ce  str r2, [sp, #0x14]
 *   0x080054d0  mov r1, r3
 *   0x080054d2  mov r0, fp
 *   0x080054d4  bl #0x800a4b4
 *   0x080054d8  mov lr, r0
 *   0x080054da  ldr.w r0, [fp, #0x14]
 *   0x080054de  ldr r2, [sp, #0x14]
 *   0x080054e0  mov r1, r0
 *   0x080054e2  ldr r3, [r1, #4]!
 *   0x080054e6  cmp lr, r3
 *   0x080054e8  bhs #0x800553a
 *   0x080054ea  ldr.w r2, [r0, r2, lsl #3]
 *   0x080054ee  add.w r3, sb, r2
 *   0x080054f2  rsbs r2, r2, #0
 *   0x080054f4  ands r3, r2
 *   0x080054f6  ldr r2, [sp, #8]
 *   0x080054f8  add r2, r6
 *   0x080054fa  cmp r3, r2
 *   0x080054fc  ldr.w r2, [r8, #0xe8]
 *   0x08005500  it lo
 *   0x08005502  sub.w r7, r3, sb
 *   0x08005506  bic r7, r7, #1
 *   0x0800550a  ldr r3, [r2, #0x10]
 *   0x0800550c  cmp r7, #2
 *   0x0800550e  mov r5, r3
 *   0x08005510  bne #0x8005544
 *   0x08005512  tst.w sl, #1
 *   0x08005516  beq #0x8005544
 *   0x08005518  ldrb.w r2, [sl]
 *   0x0800551c  strb.w r2, [sp, #0x1e]
 *   0x08005520  ldrb.w r2, [sl, #1]
 *   0x08005524  strb.w r2, [sp, #0x1f]
 *   0x08005528  mov r3, r7
 *   0x0800552a  add.w r2, sp, #0x1e
 *   0x0800552e  mov r1, sb
 *   0x08005530  mov r0, fp
 *   0x08005532  blx r5
 *   0x08005534  cbnz r0, #0x800554a
 *   0x08005536  add r4, r7
 *   0x08005538  b #0x8005426
 *   0x0800553a  adds r2, #1
 *   0x0800553c  ldr.w r5, [r1, r2, lsl #3]
 *   0x08005540  add r3, r5
 *   0x08005542  b #0x80054e6
 *   0x08005544  mov r3, r7
 *   0x08005546  mov r2, sl
 *   0x08005548  b #0x800552e
 *   0x0800554a  adds r0, #2
 *   0x0800554c  beq.w #0x800542a
 *   0x08005550  movs r0, #5
 *   0x08005552  b #0x8005454
 *   0x08005554  movs r0, #2
 *   0x08005556  b #0x8005454
 *   0x08005558  movs r0, #3
 *   0x0800555a  b #0x8005454
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004ce0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a4b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080053bc"), used))
uint32_t boot_080053bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080053bc;
L080053bc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0428FCDCu;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r1;
    r6 = r2;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3)));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L080053dc;
L080053d4:
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
L080053dc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Du;
    r1 = r6;
    r0 = (r5 | 0x08000000u);
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r3;
    r0 = ext_08004ce0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 973));
    if (r3 == 0) goto L080053f8;
L080053f6:
    goto L080053f6;
L080053f8:
    r4 = 0x04015000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1816)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    r2 = (r5 & ~0x08000000u);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r8 = r4;
    if (fC) goto L08005554;
L08005410:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005558;
L08005416:
    r2 = r2 + r6;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005558;
L0800541e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    if (r3 == 0) goto L08005444;
L08005424:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005426:
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800545e;
L0800542a:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3)));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800543c;
L08005434:
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
L0800543c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005444:
    r0 = ext_08003174(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005424;
L08005450:
    r0 = ~0x0000000Du;
L08005454:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0800545e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 236));
    r2 = *(volatile uint32_t *)((_frame + 948));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r9 = r3 + r4;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r10 = r3 + r4;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 236));
    r3 = r3 + r4;
    r1 = r3;
    r0 = r7;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_0800a4b4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 232));
    r1 = r0;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = r7;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r11)(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 980));
    r0 = ext_0800b808(r0, r1, r2, r3);
    r2 = (r9 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080054b0;
L080054a8:
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 964));
    if (!fZ) goto L080054ca;
L080054b0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 232));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 236));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = r10;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r7)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800554a;
L080054c6:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08005426;
L080054ca:
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 236));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r1 = r3;
    r0 = r11;
    r0 = ext_0800a4b4(r0, r1, r2, r3);
    lr_ = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 20));
    r2 = *(volatile uint32_t *)((_frame + 964));
    r1 = r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r1 = (uint32_t)_ea;
L080054e6:
    { int64_t _d = (int64_t)(lr_) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r3)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800553a;
L080054ea:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r2 << 3)));
    r3 = r9 + r2;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 952));
    r2 = r2 + r6;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 232));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r7 = r3 - r9;
    }
    r7 = (r7 & ~0x00000001u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3;
    if (!fZ) goto L08005544;
L08005512:
    _res = (r10 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005544;
L08005518:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    *(volatile uint8_t *)((_frame + 974)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 1));
    *(volatile uint8_t *)((_frame + 975)) = (uint8_t)r2;
    r3 = r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Eu;
L0800552e:
    r1 = r9;
    r0 = r11;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r5)(r0, r1, r2, r3);
    if (r0 != 0) goto L0800554a;
L08005536:
    r4 = r4 + r7;
    goto L08005426;
L0800553a:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r2 << 3)));
    r3 = r3 + r5;
    goto L080054e6;
L08005544:
    r3 = r7;
    r2 = r10;
    goto L0800552e;
L0800554a:
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0800542a;
L08005550:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005454;
L08005554:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005454;
L08005558:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005454;
    return r0;
}
