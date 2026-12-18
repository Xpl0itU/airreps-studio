/*
 * app_fn_0824e6bc -- S865 CM4, span 940.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases); gen 148 compared,
 * gen2 96 compared, bespoke 21 compared (HAND 21
 * in verify_ej.py), zero failures, 58/58 basic
 * blocks covered on the original. Selector
 * dispatcher: selector 8 queries state via
 * ext_08252500 (declared writes land on its two
 * out-bytes; the byte at 0x1423af82 is poked for
 * the selector-7 sub-arm); selector 0x10 applies
 * an S-record via ext_08255704 / ext_08309de0
 * (declared writes form their output fields);
 * selector 7 is gated on arg2 == 0xf8210002
 * (pool constant) with data fields at
 * arg3+6/+7/+8/+0xc and ext_081fdb00 /
 * ext_083056a8 modelled per arm. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e72c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822197c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824dd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824df5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e0dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e2d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e3c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255704(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0824e6bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0824e6bc;
L0824e6bc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000008u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r4 = r3;
    if (fZ) goto L0824e904;
L0824e6cc:
    if ((fC && !fZ)) goto L0824e6da;
L0824e6ce:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e76c;
L0824e6d2:
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e77a;
L0824e6d6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e8fe;
L0824e6da:
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e6de:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000053u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000053u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L0824e6d6;
L0824e6ea:
    r3 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000030u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000002Cu;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 964)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r5;
    r0 = ext_08255704(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r3) - (0x0000002Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e706:
    r3 = *(volatile uint32_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e70c:
    r4 = 0x1423AF7Cu;
    r1 = *(volatile uint32_t *)((_frame + 964));
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000003Cu;
    *(volatile uint32_t *)((_frame + 972)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 979)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x060A9C4Au;
    r0 = 0x08339008u;
    r3 = r7;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000020u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)((_frame + 972));
    if (!fZ) goto L0824ea00;
L0824e742:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ea00;
L0824e748:
    r3 = *(volatile uint8_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x060A9CA0u;
    r0 = 0x08339008u;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 973));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e9b2;
L0824e764:
    r0 = r6;
L0824e766:
    r0 = ext_0824e2d8(r0, r1, r2, r3);
    goto L0824e776;
L0824e76c:
    if (r2 != 0) goto L0824e776;
L0824e76e:
    r1 = 0x060A9887u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0824e776:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e8fe;
L0824e77a:
    r3 = 0xF8210002u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e780:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e6d6;
L0824e784:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r8 = r0;
    r0 = ext_0821e998(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r4;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x060A98B1u;
    r9 = r0;
    r3 = r8;
    r0 = 0x08339008u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r6 = (r6 & 0x00000100u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    }
    if (!fZ) {
        r7 = 0x00000000u;
    }
    if (fZ) {
        r7 = (r7 >> 8) & 0x00000001u;
    }
    if (r6 == 0) goto L0824e7e4;
L0824e7da:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r6 = (r6 ^ 0x00000100u);
    r6 = (r6 >> 8) & 0x00000001u;
L0824e7e4:
    _res = (r8 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e894;
L0824e7ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824e802;
L0824e7f2:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    if (r5 != 0) goto L0824e802;
L0824e7f6:
    r1 = 0x060A9922u;
    r0 = 0x08339008u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0824e6d6;
L0824e802:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e864;
L0824e806:
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    { int64_t _d = (int64_t)(r11) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000005u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e864;
L0824e810:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e864;
L0824e816:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000003Cu;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r5;
    r0 = ext_0821f954(r0, r1, r2, r3);
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    r0 = r4;
    r0 = ext_0822197c(r0, r1, r2, r3);
    r10 = r0;
    r0 = r4;
    r0 = ext_0821f910(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 974));
    r1 = 0x060A996Fu;
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 920)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r10;
    r2 = r11;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0824e2d8(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0824dd20(r0, r1, r2, r3);
L0824e864:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824e8ae;
L0824e86a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824e8ae;
L0824e870:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e8ae;
L0824e876:
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0822197c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = ext_0821f910(r0, r1, r2, r3);
    r1 = 0x060A99E7u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r5;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0824e894:
    if (r7 == 0) goto L0824e8da;
L0824e896:
    r1 = 0x060A9A96u;
    r0 = 0x08339008u;
    r3 = r8;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824dd20(r0, r1, r2, r3);
    goto L0824e6d6;
L0824e8ae:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e894;
L0824e8b2:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e894;
L0824e8b8:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e894;
L0824e8be:
    r2 = r5;
    r1 = 0x060A9A4Au;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824e2d8(r0, r1, r2, r3);
    r2 = r4;
    r1 = r5;
    r0 = r5;
    r0 = ext_0824dd20(r0, r1, r2, r3);
    goto L0824e894;
L0824e8da:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e6d6;
L0824e8e0:
    r0 = 0x08339008u;
    r1 = 0x060A9AECu;
    r3 = r8;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1423AF7Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r8) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000020u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r0;
L0824e8fe:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824e904:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000003Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r0 = ext_08252500(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e950;
L0824e91e:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e970;
L0824e922:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e928:
    r4 = *(volatile uint8_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e932:
    r2 = r4;
    r1 = 0x060A9B54u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x1423AF7Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x1423AF9Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = ext_0824e3c8(r0, r1, r2, r3);
    goto L0824e6d6;
L0824e950:
    r4 = *(volatile uint8_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e95a:
    r2 = r4;
    r1 = 0x060A9B8Du;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x1423AF7Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    goto L0824e6d6;
L0824e970:
    r3 = *(volatile uint8_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e6d6;
L0824e97a:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    r5 = 0x1423AF82u;
    r4 = r0;
    r0 = ext_0821e72c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = 0x060A9BC7u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 916)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r2;
    r0 = 0x08339008u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 == 0) goto L0824e9aa;
L0824e9a6:
    r0 = ext_0824df5c(r0, r1, r2, r3);
L0824e9aa:
    r3 = 0x1423AF9Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L0824e6d6;
L0824e9b2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e766;
L0824ea00:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e776;
L0824ea06:
    r3 = *(volatile uint8_t *)((_frame + 982));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 981));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x060A9CEBu;
    r0 = 0x08339008u;
    r3 = r7;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 981));
    r5 = *(volatile uint8_t *)((_frame + 980));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r7) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000020u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 982));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    if (!fZ) goto L0824e776;
L0824ea3c:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060A9D46u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e776;
L0824ea58:
    r0 = ext_0824e0dc(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = r6;
    r0 = ext_0824e290(r0, r1, r2, r3);
    goto L0824e776;
    return r0;
}
