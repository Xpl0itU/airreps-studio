/*
 * func_08201284 — S865 CM4 image, flash 0x08201284, 410 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08201284  push {r0, r1, r4, r5, r6, lr}
 *   0x08201286  mov r5, r0
 *   0x08201288  mov.w r0, #0x408
 *   0x0820128c  bl #0x8309830
 *   0x08201290  mov r4, r0
 *   0x08201292  cmp r0, #0
 *   0x08201294  beq.w #0x8201418
 *   0x08201298  mov.w r2, #0x408
 *   0x0820129c  movs r1, #0
 *   0x0820129e  bl #0x820c1fc
 *   0x082012a2  movs r3, #0
 *   0x082012a4  str.w r3, [r4, #0x404]
 *   0x082012a8  ldr r3, [r5]
 *   0x082012aa  str r3, [sp, #4]
 *   0x082012ac  ldr r3, [pc, #0x170]
 *   0x082012ae  str r3, [sp]
 *   0x082012b0  ldr r1, [pc, #0x170]
 *   0x082012b2  ldr r0, [pc, #0x174]
 *   0x082012b4  movs r3, #1
 *   0x082012b6  movw r2, #0x133
 *   0x082012ba  bl #0x8308db0
 *   0x082012be  ldrb r3, [r5, #0x10]
 *   0x082012c0  cmp r3, #2
 *   0x082012c2  bne #0x8201362
 *   0x082012c4  ldr r0, [r5]
 *   0x082012c6  add.w r6, r0, #0xd
 *   0x082012ca  ldr r0, [pc, #0x160]
 *   0x082012cc  bl #0x820c22e
 *   0x082012d0  ldr r1, [pc, #0x158]
 *   0x082012d2  mov r2, r0
 *   0x082012d4  mov r0, r6
 *   0x082012d6  bl #0x820c214
 *   0x082012da  cmp r0, #0
 *   0x082012dc  bne #0x8201366
 *   0x082012de  bl #0x81fdb00
 *   0x082012e2  mov r5, r0
 *   0x082012e4  cbnz r0, #0x82012fe
 *   0x082012e6  ldr r0, [pc, #0x148]
 *   0x082012e8  bl #0x81cb184
 *   0x082012ec  ldr r1, [pc, #0x140]
 *   0x082012ee  adds r2, r0, #1
 *   0x082012f0  mov r0, r4
 *   0x082012f2  bl #0x8306458
 *   0x082012f6  movs r3, #0x40
 *   0x082012f8  str.w r3, [r4, #0x404]
 *   0x082012fc  b #0x8201326
 *   0x082012fe  cmp r0, #0x10
 *   0x08201300  bne #0x820130e
 *   0x08201302  ldr r0, [pc, #0x130]
 *   0x08201304  bl #0x81cb184
 *   0x08201308  ldr r1, [pc, #0x128]
 *   0x0820130a  adds r2, r0, #1
 *   0x0820130c  b #0x82012f0
 *   0x0820130e  cmp r0, #0x40
 *   0x08201310  bne #0x8201342
 *   0x08201312  ldr r0, [pc, #0x124]
 *   0x08201314  bl #0x81cb184
 *   0x08201318  ldr r1, [pc, #0x11c]
 *   0x0820131a  adds r2, r0, #1
 *   0x0820131c  mov r0, r4
 *   0x0820131e  bl #0x8306458
 *   0x08201322  str.w r5, [r4, #0x404]
 *   0x08201326  mov r0, r4
 *   0x08201328  bl #0x81cb184
 *   0x0820132c  strh.w r0, [r4, #0x400]
 *   0x08201330  mov r0, r4
 *   0x08201332  bl #0x822b1f4
 *   0x08201336  mov r0, r4
 *   0x08201338  bl #0x8309e90
 *   0x0820133c  movs r0, #0
 *   0x0820133e  add sp, #8
 *   0x08201340  pop {r4, r5, r6, pc}
 *   0x08201342  cmp r0, #0x20
 *   0x08201344  bne #0x8201352
 *   0x08201346  ldr r0, [pc, #0xf4]
 *   0x08201348  bl #0x81cb184
 *   0x0820134c  ldr r1, [pc, #0xec]
 *   0x0820134e  adds r2, r0, #1
 *   0x08201350  b #0x82012f0
 *   0x08201352  ldr r0, [pc, #0xec]
 *   0x08201354  bl #0x81cb184
 *   0x08201358  ldr r1, [pc, #0xe4]
 *   0x0820135a  adds r2, r0, #1
 *   0x0820135c  mov r0, r4
 *   0x0820135e  bl #0x8306458
 *   0x08201362  movs r3, #0x80
 *   0x08201364  b #0x82012f8
 *   0x08201366  ldr r0, [r5]
 *   0x08201368  add.w r6, r0, #0xd
 *   0x0820136c  ldr r0, [pc, #0xd4]
 *   0x0820136e  bl #0x820c22e
 *   0x08201372  ldr r1, [pc, #0xd0]
 *   0x08201374  mov r2, r0
 *   0x08201376  mov r0, r6
 *   0x08201378  bl #0x820c214
 *   0x0820137c  cmp r0, #0
 *   0x0820137e  bne #0x820140c
 *   0x08201380  ldr r0, [r5]
 *   0x08201382  add.w r6, r0, #0x11
 *   0x08201386  ldr r0, [pc, #0xc0]
 *   0x08201388  bl #0x820c22e
 *   0x0820138c  ldr r1, [pc, #0xb8]
 *   0x0820138e  mov r2, r0
 *   0x08201390  mov r0, r6
 *   0x08201392  bl #0x820c214
 *   0x08201396  cbnz r0, #0x82013b6
 *   0x08201398  bl #0x81fdb04
 *   0x0820139c  movs r3, #0x40
 *   0x0820139e  str.w r3, [r4, #0x404]
 *   0x082013a2  ldr.w r3, [r4, #0x404]
 *   0x082013a6  cmp r3, #0x40
 *   0x082013a8  bne #0x8201326
 *   0x082013aa  bl #0x8221b9c
 *   0x082013ae  movs r0, #0
 *   0x082013b0  bl #0x821ece4
 *   0x082013b4  b #0x8201326
 *   0x082013b6  ldr r0, [r5]
 *   0x082013b8  add.w r6, r0, #0x11
 *   0x082013bc  ldr r0, [pc, #0x8c]
 *   0x082013be  bl #0x820c22e
 *   0x082013c2  ldr r1, [pc, #0x88]
 *   0x082013c4  mov r2, r0
 *   0x082013c6  mov r0, r6
 *   0x082013c8  bl #0x820c214
 *   0x082013cc  cbnz r0, #0x82013d2
 *   0x082013ce  movs r0, #0x10
 *   0x082013d0  b #0x8201398
 *   0x082013d2  ldr r0, [r5]
 *   0x082013d4  add.w r6, r0, #0x11
 *   0x082013d8  ldr r0, [pc, #0x74]
 *   0x082013da  bl #0x820c22e
 *   0x082013de  ldr r1, [pc, #0x70]
 *   0x082013e0  mov r2, r0
 *   0x082013e2  mov r0, r6
 *   0x082013e4  bl #0x820c214
 *   0x082013e8  cbnz r0, #0x82013ee
 *   0x082013ea  movs r0, #0x40
 *   0x082013ec  b #0x8201398
 *   0x082013ee  ldr r0, [pc, #0x64]
 *   0x082013f0  ldr r5, [r5]
 *   0x082013f2  bl #0x820c22e
 *   0x082013f6  adds r5, #0x11
 *   0x082013f8  mov r2, r0
 *   0x082013fa  ldr r1, [pc, #0x58]
 *   0x082013fc  mov r0, r5
 *   0x082013fe  bl #0x820c214
 *   0x08201402  cbnz r0, #0x8201408
 *   0x08201404  movs r0, #0x20
 *   0x08201406  b #0x8201398
 *   0x08201408  movs r3, #0x80
 *   0x0820140a  b #0x820139e
 *   0x0820140c  ldr r0, [pc, #0x48]
 *   0x0820140e  bl #0x81cb184
 *   0x08201412  ldr r1, [pc, #0x44]
 *   0x08201414  adds r2, r0, #1
 *   0x08201416  b #0x820135c
 *   0x08201418  mov.w r0, #-1
 *   0x0820141c  b #0x820133e
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c22e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ece4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08201284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08201284;
L08201284:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = 0x00000408u;
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08201418;
L08201298:
    r2 = 0x00000408u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r3 = 0x0830FB1Fu;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = 0x0830FDA7u;
    r0 = 0x08338C50u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0133u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201362;
L082012c4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0 + 0x0000000Du;
    r0 = 0x083117F4u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x083117F4u;
    r2 = r0;
    r0 = r6;
    r0 = ext_0820c214(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201366;
L082012de:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082012fe;
L082012e6:
    r0 = 0x0830FB3Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FB3Fu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L082012f0:
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082012f8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    goto L08201326;
L082012fe:
    { int64_t _d = (int64_t)(r0) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000010u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820130e;
L08201302:
    r0 = 0x0830FB51u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FB51u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082012f0;
L0820130e:
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201342;
L08201312:
    r0 = 0x0830FB65u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FB65u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r5;
L08201326:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820133e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08201342:
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201352;
L08201346:
    r0 = 0x0830FB78u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FB78u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082012f0;
L08201352:
    r0 = 0x0830FB8Du;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FB8Du;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L0820135c:
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
L08201362:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082012f8;
L08201366:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0 + 0x0000000Du;
    r0 = 0x083131F1u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x083131F1u;
    r2 = r0;
    r0 = r6;
    r0 = ext_0820c214(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820140c;
L08201380:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0 + 0x00000011u;
    r0 = 0x0830FBA5u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FBA5u;
    r2 = r0;
    r0 = r6;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L082013b6;
L08201398:
    r0 = ext_081fdb04(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820139e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201326;
L082013aa:
    r0 = ext_08221b9c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821ece4(r0, r1, r2, r3);
    goto L08201326;
L082013b6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0 + 0x00000011u;
    r0 = 0x0830FBAAu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FBAAu;
    r2 = r0;
    r0 = r6;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L082013d2;
L082013ce:
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08201398;
L082013d2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0 + 0x00000011u;
    r0 = 0x0830FBB1u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FBB1u;
    r2 = r0;
    r0 = r6;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L082013ee;
L082013ea:
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08201398;
L082013ee:
    r0 = 0x0830FBB7u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0820c22e(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000011u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000011u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = r0;
    r1 = 0x0830FBB7u;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08201408;
L08201404:
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08201398;
L08201408:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820139e;
L0820140c:
    r0 = 0x0830FBBFu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FBBFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0820135c;
L08201418:
    r0 = 0xFFFFFFFFu;
    goto L0820133e;
    return r0;
}
