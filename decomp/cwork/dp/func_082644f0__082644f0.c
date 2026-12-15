/*
 * func_082644f0 — S865 CM4 image, flash 0x082644F0, 194 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082644f0  push {r4, r5, r6, r7, lr}
 *   0x082644f2  mov.w r0, #0x408
 *   0x082644f6  sub sp, #0x24
 *   0x082644f8  mov r5, r1
 *   0x082644fa  mov r6, r2
 *   0x082644fc  mov r7, r3
 *   0x082644fe  bl #0x8309830
 *   0x08264502  strd r6, r7, [sp]
 *   0x08264506  mov r4, r0
 *   0x08264508  ldr r1, [pc, #0xa8]
 *   0x0826450a  ldr r0, [pc, #0xac]
 *   0x0826450c  mov r3, r5
 *   0x0826450e  movs r2, #3
 *   0x08264510  bl #0x8309260
 *   0x08264514  cbz r4, #0x826455c
 *   0x08264516  mov.w r2, #0x408
 *   0x0826451a  movs r1, #0
 *   0x0826451c  mov r0, r4
 *   0x0826451e  bl #0x82665c0
 *   0x08264522  cmp r6, #1
 *   0x08264524  beq #0x8264530
 *   0x08264526  cmp r6, #2
 *   0x08264528  beq #0x8264560
 *   0x0826452a  cbnz r6, #0x826453c
 *   0x0826452c  ldr r2, [pc, #0x8c]
 *   0x0826452e  b #0x8264532
 *   0x08264530  ldr r2, [pc, #0x8c]
 *   0x08264532  mov.w r1, #0x400
 *   0x08264536  mov r0, r4
 *   0x08264538  bl #0x83062e0
 *   0x0826453c  movs r3, #0x10
 *   0x0826453e  str.w r3, [r4, #0x404]
 *   0x08264542  mov r0, r4
 *   0x08264544  bl #0x81cb184
 *   0x08264548  uxth r0, r0
 *   0x0826454a  strh.w r0, [r4, #0x400]
 *   0x0826454e  cbz r0, #0x8264556
 *   0x08264550  mov r0, r4
 *   0x08264552  bl #0x822b1f4
 *   0x08264556  mov r0, r4
 *   0x08264558  bl #0x8309e90
 *   0x0826455c  add sp, #0x24
 *   0x0826455e  pop {r4, r5, r6, r7, pc}
 *   0x08264560  movs r2, #0x10
 *   0x08264562  movs r1, #0
 *   0x08264564  add.w r0, sp, r2
 *   0x08264568  str r1, [sp, #0xc]
 *   0x0826456a  bl #0x82665c0
 *   0x0826456e  cbnz r7, #0x8264596
 *   0x08264570  cmp r5, #0x40
 *   0x08264572  bne #0x826458c
 *   0x08264574  ldr r1, [pc, #0x4c]
 *   0x08264576  add r0, sp, #0xc
 *   0x08264578  bl #0x83063fe
 *   0x0826457c  ldr r2, [pc, #0x48]
 *   0x0826457e  add r3, sp, #0xc
 *   0x08264580  mov.w r1, #0x400
 *   0x08264584  mov r0, r4
 *   0x08264586  bl #0x83062e0
 *   0x0826458a  b #0x826453c
 *   0x0826458c  cmp r5, #0x20
 *   0x0826458e  ite eq
 *   0x08264590  ldr r1, [pc, #0x38]
 *   0x08264592  ldr r1, [pc, #0x3c]
 *   0x08264594  b #0x8264576
 *   0x08264596  cmp r5, #0x40
 *   0x08264598  bne #0x82645a8
 *   0x0826459a  ldr r1, [pc, #0x30]
 *   0x0826459c  add r0, sp, #0xc
 *   0x0826459e  bl #0x83063fe
 *   0x082645a2  ldr r2, [pc, #0x30]
 *   0x082645a4  add r3, sp, #0xc
 *   0x082645a6  b #0x8264580
 *   0x082645a8  cmp r5, #0x20
 *   0x082645aa  ite eq
 *   0x082645ac  ldr r1, [pc, #0x14]
 *   0x082645ae  ldr r1, [pc, #0x20]
 *   0x082645b0  b #0x826459c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063fe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082644f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082644f0;
L082644f0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x00000408u;
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r0 = ext_08309830(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 968)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r7;
    r4 = r0;
    r1 = 0x060C0E64u;
    r0 = 0x08338C18u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L0826455c;
L08264516:
    r2 = 0x00000408u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264530;
L08264526:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264560;
L0826452a:
    if (r6 != 0) goto L0826453c;
L0826452c:
    r2 = 0x08329420u;
    goto L08264532;
L08264530:
    r2 = 0x0832940Cu;
L08264532:
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
L0826453c:
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r0 = r0 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    if (r0 == 0) goto L08264556;
L08264550:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
L08264556:
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
L0826455c:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08264560:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + r2;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r7 != 0) goto L08264596;
L08264570:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826458c;
L08264574:
    r1 = 0x08329432u;
L08264576:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_083063fe(r0, r1, r2, r3);
    r2 = 0x08329461u;
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
L08264580:
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L0826453c;
L0826458c:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x08329443u;
    }
    if (!fZ) {
        r1 = 0x08329452u;
    }
    goto L08264576;
L08264596:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082645a8;
L0826459a:
    r1 = 0x08329443u;
L0826459c:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_083063fe(r0, r1, r2, r3);
    r2 = 0x08329475u;
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    goto L08264580;
L082645a8:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x08329432u;
    }
    if (!fZ) {
        r1 = 0x08329452u;
    }
    goto L0826459c;
    return r0;
}
