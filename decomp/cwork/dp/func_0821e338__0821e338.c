/*
 * func_0821e338 — S865 CM4 image, flash 0x0821E338, 76 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821e338  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0821e33c  bl #0x82219fc
 *   0x0821e340  ldr r5, [pc, #0x40]
 *   0x0821e342  ldr r7, [pc, #0x44]
 *   0x0821e344  ldr.w r8, [pc, #0x44]
 *   0x0821e348  mov r6, r0
 *   0x0821e34a  movs r4, #0
 *   0x0821e34c  cmp r4, #6
 *   0x0821e34e  bne #0x821e354
 *   0x0821e350  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0821e354  ldr r0, [r5]
 *   0x0821e356  cbz r0, #0x821e376
 *   0x0821e358  bl #0x8295e70
 *   0x0821e35c  mov r1, r0
 *   0x0821e35e  cbz r0, #0x821e37c
 *   0x0821e360  movs r2, #6
 *   0x0821e362  mov r0, r6
 *   0x0821e364  bl #0x820e4ae
 *   0x0821e368  cbnz r0, #0x821e37c
 *   0x0821e36a  mov r3, r4
 *   0x0821e36c  movs r2, #1
 *   0x0821e36e  mov r1, r7
 *   0x0821e370  mov r0, r8
 *   0x0821e372  bl #0x8309260
 *   0x0821e376  adds r4, #1
 *   0x0821e378  adds r5, #0x14
 *   0x0821e37a  b #0x821e34c
 *   0x0821e37c  ldr r0, [r5]
 *   0x0821e37e  bl #0x821e300
 *   0x0821e382  b #0x821e376
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821e338(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821e338;
L0821e338:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082219fc(r0, r1, r2, r3);
    r5 = 0x142339C8u;
    r7 = 0x06081852u;
    r8 = 0x08339484u;
    r6 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821e34c:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821e354;
L0821e350:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821e354:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r0 == 0) goto L0821e376;
L0821e358:
    r0 = ext_08295e70(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L0821e37c;
L0821e360:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0821e37c;
L0821e36a:
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
L0821e376:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0821e34c;
L0821e37c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0821e300(r0, r1, r2, r3);
    goto L0821e376;
    return r0;
}
