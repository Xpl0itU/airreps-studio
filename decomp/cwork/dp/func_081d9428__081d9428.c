/*
 * func_081d9428 — S865 CM4 image, flash 0x081D9428, 614 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081d9428  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081d942c  mov r7, r3
 *   0x081d942e  mov r4, r0
 *   0x081d9430  mov r8, r1
 *   0x081d9432  mov sb, r2
 *   0x081d9434  bl #0x81d6c00
 *   0x081d9438  ldr r3, [pc, #0x254]
 *   0x081d943a  cmp r0, r3
 *   0x081d943c  bhi #0x81d9498
 *   0x081d943e  bic r3, r4, #0x100
 *   0x081d9442  movw r1, #0x2202
 *   0x081d9446  cmp r3, r1
 *   0x081d9448  uxth r2, r3
 *   0x081d944a  beq #0x81d945c
 *   0x081d944c  movw r3, #0x2402
 *   0x081d9450  cmp r2, r3
 *   0x081d9452  beq #0x81d945c
 *   0x081d9454  movw r3, #0x2702
 *   0x081d9458  cmp r4, r3
 *   0x081d945a  bne #0x81d9498
 *   0x081d945c  movs r1, #1
 *   0x081d945e  mov r0, r1
 *   0x081d9460  bl #0x81d6b70
 *   0x081d9464  movs r6, #1
 *   0x081d9466  cmp r7, #0
 *   0x081d9468  beq.w #0x81d95ec
 *   0x081d946c  movw r3, #0x601
 *   0x081d9470  cmp r4, r3
 *   0x081d9472  ldr r0, [pc, #0x220]
 *   0x081d9474  bhi #0x81d9538
 *   0x081d9476  cmp.w r4, #0x600
 *   0x081d947a  bhs #0x81d9558
 *   0x081d947c  cmp r4, #0x28
 *   0x081d947e  beq.w #0x81d95e0
 *   0x081d9482  bhi #0x81d949c
 *   0x081d9484  cmp r4, #0x27
 *   0x081d9486  beq.w #0x81d95c6
 *   0x081d948a  ldr r3, [pc, #0x20c]
 *   0x081d948c  strh r4, [r3, #0xc]
 *   0x081d948e  movs r3, #1
 *   0x081d9490  strb.w r3, [r0, #0x108]
 *   0x081d9494  movs r5, #4
 *   0x081d9496  b #0x81d94be
 *   0x081d9498  movs r6, #0
 *   0x081d949a  b #0x81d9466
 *   0x081d949c  movw r3, #0x301
 *   0x081d94a0  cmp r4, r3
 *   0x081d94a2  bhi #0x81d950e
 *   0x081d94a4  cmp.w r4, #0x300
 *   0x081d94a8  bhs #0x81d9524
 *   0x081d94aa  sub.w r3, r4, #0x200
 *   0x081d94ae  cmp r3, #1
 *   0x081d94b0  bhi #0x81d948a
 *   0x081d94b2  ldr r3, [pc, #0x1e4]
 *   0x081d94b4  strh r4, [r3]
 *   0x081d94b6  movs r3, #1
 *   0x081d94b8  strb.w r3, [r0, #0x10b]
 *   0x081d94bc  movs r5, #8
 *   0x081d94be  mov r2, sb
 *   0x081d94c0  mov r1, r8
 *   0x081d94c2  mov r0, r4
 *   0x081d94c4  bl #0x81d92f8
 *   0x081d94c8  cbz r7, #0x81d9508
 *   0x081d94ca  ldr r7, [pc, #0x1c8]
 *   0x081d94cc  ldr.w fp, [pc, #0x1d0]
 *   0x081d94d0  mov.w r8, #0
 *   0x081d94d4  cmp r5, #4
 *   0x081d94d6  uxth.w sl, r8
 *   0x081d94da  bne.w #0x81d95f0
 *   0x081d94de  ldrb.w r3, [r7, #0x108]
 *   0x081d94e2  cmp r3, #0
 *   0x081d94e4  bne.w #0x81d9638
 *   0x081d94e8  cbz r6, #0x81d94f6
 *   0x081d94ea  movs r1, #0
 *   0x081d94ec  movs r0, #1
 *   0x081d94ee  bl #0x81d6b70
 *   0x081d94f2  bl #0x81d6c00
 *   0x081d94f6  uxth.w r3, r8
 *   0x081d94fa  str r3, [sp]
 *   0x081d94fc  ldr r1, [pc, #0x19c]
 *   0x081d94fe  ldr r0, [pc, #0x1a0]
 *   0x081d9500  mov r3, r4
 *   0x081d9502  movs r2, #2
 *   0x081d9504  bl #0x8309260
 *   0x081d9508  add sp, #0xc
 *   0x081d950a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081d950e  movw r3, #0x401
 *   0x081d9512  cmp r4, r3
 *   0x081d9514  bhi #0x81d9532
 *   0x081d9516  cmp.w r4, #0x400
 *   0x081d951a  bhs #0x81d9524
 *   0x081d951c  sub.w r3, r4, #0x308
 *   0x081d9520  cmp r3, #1
 *   0x081d9522  bhi #0x81d948a
 *   0x081d9524  ldr r3, [pc, #0x170]
 *   0x081d9526  strh r4, [r3, #2]
 *   0x081d9528  movs r3, #1
 *   0x081d952a  strb.w r3, [r0, #0x10c]
 *   0x081d952e  movs r5, #0x10
 *   0x081d9530  b #0x81d94be
 *   0x081d9532  subw r3, r4, #0x407
 *   0x081d9536  b #0x81d9520
 *   0x081d9538  movw r3, #0xd05
 *   0x081d953c  cmp r4, r3
 *   0x081d953e  ldr r2, [pc, #0x158]
 *   0x081d9540  beq #0x81d95d4
 *   0x081d9542  bhi #0x81d9578
 *   0x081d9544  movw r3, #0x701
 *   0x081d9548  cmp r4, r3
 *   0x081d954a  bhi #0x81d9564
 *   0x081d954c  cmp.w r4, #0x700
 *   0x081d9550  bhs #0x81d956c
 *   0x081d9552  cmp.w r4, #0x620
 *   0x081d9556  bne #0x81d948a
 *   0x081d9558  ldr r3, [pc, #0x13c]
 *   0x081d955a  movs r5, #1
 *   0x081d955c  strh r4, [r3, #4]
 *   0x081d955e  strb.w r5, [r0, #0x10a]
 *   0x081d9562  b #0x81d94be
 *   0x081d9564  sub.w r3, r4, #0x780
 *   0x081d9568  cmp r3, #1
 *   0x081d956a  bhi #0x81d948a
 *   0x081d956c  movs r3, #1
 *   0x081d956e  strh r4, [r2, #6]
 *   0x081d9570  strb.w r3, [r0, #0x109]
 *   0x081d9574  movs r5, #2
 *   0x081d9576  b #0x81d94be
 *   0x081d9578  movw r3, #0x2403
 *   0x081d957c  cmp r4, r3
 *   0x081d957e  bhi #0x81d95a2
 *   0x081d9580  movw r3, #0x2401
 *   0x081d9584  cmp r4, r3
 *   0x081d9586  bhi #0x81d9524
 *   0x081d9588  movw r3, #0x2203
 *   0x081d958c  cmp r4, r3
 *   0x081d958e  bhi #0x81d959a
 *   0x081d9590  movw r3, #0x2201
 *   0x081d9594  cmp r4, r3
 *   0x081d9596  bhi #0x81d94b2
 *   0x081d9598  b #0x81d948a
 *   0x081d959a  sub.w r3, r4, #0x2300
 *   0x081d959e  subs r3, #2
 *   0x081d95a0  b #0x81d9520
 *   0x081d95a2  movw r3, #0x2703
 *   0x081d95a6  cmp r4, r3
 *   0x081d95a8  bhi #0x81d95be
 *   0x081d95aa  movw r3, #0x2701
 *   0x081d95ae  cmp r4, r3
 *   0x081d95b0  bhi #0x81d956c
 *   0x081d95b2  sub.w r3, r4, #0x2600
 *   0x081d95b6  subs r3, #2
 *   0x081d95b8  cmp r3, #1
 *   0x081d95ba  bls #0x81d9558
 *   0x081d95bc  b #0x81d948a
 *   0x081d95be  sub.w r3, r4, #0x2780
 *   0x081d95c2  subs r3, #2
 *   0x081d95c4  b #0x81d9568
 *   0x081d95c6  ldr r3, [pc, #0xd0]
 *   0x081d95c8  strh r4, [r3, #0xa]
 *   0x081d95ca  movs r3, #1
 *   0x081d95cc  strb.w r3, [r0, #0x10d]
 *   0x081d95d0  movs r5, #0x40
 *   0x081d95d2  b #0x81d94be
 *   0x081d95d4  movs r3, #1
 *   0x081d95d6  strh r4, [r2, #8]
 *   0x081d95d8  strb.w r3, [r0, #0x10e]
 *   0x081d95dc  movs r5, #0x80
 *   0x081d95de  b #0x81d94be
 *   0x081d95e0  movs r3, #1
 *   0x081d95e2  strb.w r3, [r0, #0x10f]
 *   0x081d95e6  mov.w r5, #0x100
 *   0x081d95ea  b #0x81d94be
 *   0x081d95ec  mov r5, r7
 *   0x081d95ee  b #0x81d94be
 *   0x081d95f0  cmp r5, #2
 *   0x081d95f2  bne #0x81d95fa
 *   0x081d95f4  ldrb.w r3, [r7, #0x109]
 *   0x081d95f8  b #0x81d94e2
 *   0x081d95fa  cmp r5, #1
 *   0x081d95fc  bne #0x81d9604
 *   0x081d95fe  ldrb.w r3, [r7, #0x10a]
 *   0x081d9602  b #0x81d94e2
 *   0x081d9604  cmp r5, #8
 *   0x081d9606  bne #0x81d960e
 *   0x081d9608  ldrb.w r3, [r7, #0x10b]
 *   0x081d960c  b #0x81d94e2
 *   0x081d960e  cmp r5, #0x10
 *   0x081d9610  bne #0x81d9618
 *   0x081d9612  ldrb.w r3, [r7, #0x10c]
 *   0x081d9616  b #0x81d94e2
 *   0x081d9618  cmp r5, #0x40
 *   0x081d961a  bne #0x81d9622
 *   0x081d961c  ldrb.w r3, [r7, #0x10d]
 *   0x081d9620  b #0x81d94e2
 *   0x081d9622  cmp r5, #0x80
 *   0x081d9624  bne #0x81d962c
 *   0x081d9626  ldrb.w r3, [r7, #0x10e]
 *   0x081d962a  b #0x81d94e2
 *   0x081d962c  cmp.w r5, #0x100
 *   0x081d9630  bne #0x81d9638
 *   0x081d9632  ldrb.w r3, [r7, #0x10f]
 *   0x081d9636  b #0x81d94e2
 *   0x081d9638  mov.w r3, #0x3e8
 *   0x081d963c  udiv sb, sl, r3
 *   0x081d9640  mls sb, r3, sb, sl
 *   0x081d9644  uxth.w sb, sb
 *   0x081d9648  cmp.w sb, #0
 *   0x081d964c  bne #0x81d9684
 *   0x081d964e  uxth.w r3, r8
 *   0x081d9652  str r3, [sp]
 *   0x081d9654  ldr r1, [pc, #0x4c]
 *   0x081d9656  mov r3, r4
 *   0x081d9658  movs r2, #2
 *   0x081d965a  mov r0, fp
 *   0x081d965c  bl #0x8309260
 *   0x081d9660  cmp.w sl, #0x3e8
 *   0x081d9664  bne #0x81d9684
 *   0x081d9666  ldr r1, [pc, #0x40]
 *   0x081d9668  mov r2, sb
 *   0x081d966a  mov r0, fp
 *   0x081d966c  bl #0x8309260
 *   0x081d9670  bl #0x81e0cc4
 *   0x081d9674  cbnz r0, #0x81d9684
 *   0x081d9676  ldr r1, [pc, #0x34]
 *   0x081d9678  movw r2, #0x50e
 *   0x081d967c  add.w r0, r1, #0x41
 *   0x081d9680  bl #0x8267e20
 *   0x081d9684  bl #0x81d9250
 *   0x081d9688  add.w r8, r8, #1
 *   0x081d968c  b #0x81d94d4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d6b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d92f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081d9428(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d9428;
L081d9428:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r3;
    r4 = r0;
    r8 = r1;
    r9 = r2;
    r0 = ext_081d6c00(r0, r1, r2, r3);
    r3 = 0x0002615Fu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9498;
L081d943e:
    r3 = (r4 & ~0x00000100u);
    r1 = 0x2202u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 & 0xFFFFu;
    if (fZ) goto L081d945c;
L081d944c:
    r3 = 0x2402u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d945c;
L081d9454:
    r3 = 0x2702u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9498;
L081d945c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081d6b70(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d9466:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d95ec;
L081d946c:
    r3 = 0x0601u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1420A264u;
    if ((fC && !fZ)) goto L081d9538;
L081d9476:
    { int64_t _d = (int64_t)(r4) - (0x00000600u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000600u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d9558;
L081d947c:
    { int64_t _d = (int64_t)(r4) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000028u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d95e0;
L081d9482:
    if ((fC && !fZ)) goto L081d949c;
L081d9484:
    { int64_t _d = (int64_t)(r4) - (0x00000027u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000027u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d95c6;
L081d948a:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 264)) = (uint8_t)r3;
    r5 = 0x00000004u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d9498:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d9466;
L081d949c:
    r3 = 0x0301u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d950e;
L081d94a4:
    { int64_t _d = (int64_t)(r4) - (0x00000300u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000300u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d9524;
L081d94aa:
    r3 = r4 - 0x00000200u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d948a;
L081d94b2:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 267)) = (uint8_t)r3;
    r5 = 0x00000008u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d94be:
    r2 = r9;
    r1 = r8;
    r0 = r4;
    r0 = ext_081d92f8(r0, r1, r2, r3);
    if (r7 == 0) goto L081d9508;
L081d94ca:
    r7 = 0x1420A264u;
    r11 = 0x08339318u;
    r8 = 0x00000000u;
L081d94d4:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r8 & 0xFFFFu;
    if (!fZ) goto L081d95f0;
L081d94de:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 264));
L081d94e2:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9638;
L081d94e8:
    if (r6 == 0) goto L081d94f6;
L081d94ea:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d6b70(r0, r1, r2, r3);
    r0 = ext_081d6c00(r0, r1, r2, r3);
L081d94f6:
    r3 = r8 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0600DC8Du;
    r0 = 0x08339318u;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d9508:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d950e:
    r3 = 0x0401u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9532;
L081d9516:
    { int64_t _d = (int64_t)(r4) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000400u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d9524;
L081d951c:
    r3 = r4 - 0x00000308u;
L081d9520:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d948a;
L081d9524:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 268)) = (uint8_t)r3;
    r5 = 0x00000010u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d9532:
    r3 = r4 - 0x00000407u;
    goto L081d9520;
L081d9538:
    r3 = 0x0D05u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x14206D78u;
    if (fZ) goto L081d95d4;
L081d9542:
    if ((fC && !fZ)) goto L081d9578;
L081d9544:
    r3 = 0x0701u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9564;
L081d954c:
    { int64_t _d = (int64_t)(r4) - (0x00000700u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000700u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d956c;
L081d9552:
    { int64_t _d = (int64_t)(r4) - (0x00000620u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000620u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d948a;
L081d9558:
    r3 = 0x14206D78u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 266)) = (uint8_t)r5;
    goto L081d94be;
L081d9564:
    r3 = r4 - 0x00000780u;
L081d9568:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d948a;
L081d956c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 265)) = (uint8_t)r3;
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d9578:
    r3 = 0x2403u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d95a2;
L081d9580:
    r3 = 0x2401u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9524;
L081d9588:
    r3 = 0x2203u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d959a;
L081d9590:
    r3 = 0x2201u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d94b2;
L081d9598:
    goto L081d948a;
L081d959a:
    r3 = r4 - 0x00002300u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L081d9520;
L081d95a2:
    r3 = 0x2703u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d95be;
L081d95aa:
    r3 = 0x2701u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d956c;
L081d95b2:
    r3 = r4 - 0x00002600u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081d9558;
L081d95bc:
    goto L081d948a;
L081d95be:
    r3 = r4 - 0x00002780u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L081d9568;
L081d95c6:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 269)) = (uint8_t)r3;
    r5 = 0x00000040u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d95d4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 270)) = (uint8_t)r3;
    r5 = 0x00000080u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d95e0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 271)) = (uint8_t)r3;
    r5 = 0x00000100u;
    goto L081d94be;
L081d95ec:
    r5 = r7;
    goto L081d94be;
L081d95f0:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d95fa;
L081d95f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 265));
    goto L081d94e2;
L081d95fa:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9604;
L081d95fe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 266));
    goto L081d94e2;
L081d9604:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d960e;
L081d9608:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 267));
    goto L081d94e2;
L081d960e:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9618;
L081d9612:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 268));
    goto L081d94e2;
L081d9618:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9622;
L081d961c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 269));
    goto L081d94e2;
L081d9622:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d962c;
L081d9626:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 270));
    goto L081d94e2;
L081d962c:
    { int64_t _d = (int64_t)(r5) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000100u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9638;
L081d9632:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 271));
    goto L081d94e2;
L081d9638:
    r3 = 0x000003E8u;
    r9 = r3 ? (r10 / r3) : 0;
    r9 = r10 - r3 * r9;
    r9 = r9 & 0xFFFFu;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9684;
L081d964e:
    r3 = r8 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0600DBDBu;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x000003E8u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9684;
L081d9666:
    r1 = 0x0600DC17u;
    r2 = r9;
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081e0cc4(r0, r1, r2, r3);
    if (r0 != 0) goto L081d9684;
L081d9676:
    r1 = 0x0600DC4Au;
    r2 = 0x050Eu;
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081d9684:
    r0 = ext_081d9250(r0, r1, r2, r3);
    r8 = r8 + 0x00000001u;
    goto L081d94d4;
    return r0;
}
