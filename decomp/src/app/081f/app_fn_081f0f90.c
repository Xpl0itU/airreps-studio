/*
 * app_fn_081f0f90 -- S865 CM4, span 628.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 62 compared
 * (HAND 28 in verify_ej.py), zero failures, 74/74
 * basic blocks covered on the original.
 * A command handler gated on the context cells at
 * 0x14230e48 / 0x14230e4c (poked), with a TBB on
 * entry r1 - 1 (selectors 1..20). The 0x081f0158
 * mode return is matched against per-arm (mode,
 * selector) pair tables in the two shared arms
 * (selectors 9..13/16 clearing the struct's +0xb
 * byte, selectors 1..5/8 setting it); selectors
 * 18, 19 and 20 are steered by their own callee
 * returns (0x081effd4 value classes, 0x081f75c4
 * mode, 0x081f0142 / 0x081f75dc / 0x081efecc /
 * 0x081f4c8c returns, entry r2 as a byte pointer).
 * Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081efecc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081efeec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081eff34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081effd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f00a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0142(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0d24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0f8a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4c8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f723c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f75c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f75dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_081f0f90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f0f90;
L081f0f90:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r3;
    r3 = 0x14230E48u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = r1;
    r6 = r2;
    r8 = r0;
    r0 = ext_081f0158(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r9;
    r5 = r0;
    r1 = 0x0602287Fu;
    r0 = 0x083393DCu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r3 = r8;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1200;
L081f0fc0:
    r3 = 0x14230E4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1200;
L081f0fca:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f0ff0;
L081f0fd0:
    switch (r3) {
    case 0: goto L081f105c;
    case 1: goto L081f105c;
    case 2: goto L081f105c;
    case 3: goto L081f105c;
    case 4: goto L081f105c;
    case 5: goto L081f0ff0;
    case 6: goto L081f0ff0;
    case 7: goto L081f105c;
    case 8: goto L081f0fe8;
    case 9: goto L081f0fe8;
    case 10: goto L081f0fe8;
    case 11: goto L081f0fe8;
    case 12: goto L081f0fe8;
    case 13: goto L081f0ff0;
    case 14: goto L081f0ff0;
    case 15: goto L081f0fe8;
    case 16: goto L081f0ff0;
    case 17: goto L081f109e;
    case 18: goto L081f10ba;
    case 19: goto L081f1130;
    default: return r0; }
L081f0fe8:
    r0 = ext_081f0f8a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff4;
L081f0ff0:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f11d4;
L081f0ff4:
    r0 = ext_081effd4(r0, r1, r2, r3);
    r6 = r0;
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff0;
L081f1002:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f101e;
L081f1006:
    { int64_t _d = (int64_t)(r4) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Du)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f1008:
    if (!fZ) goto L081f0ff0;
L081f100a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)r4;
    r2 = r4;
    if (!fZ) goto L081f104a;
L081f1014:
    r1 = 0x060228CAu;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081f0ff0;
L081f101e:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1026;
L081f1022:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f1026:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f102e;
L081f102a:
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f102e:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1036;
L081f1032:
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f1036:
    { int64_t _d = (int64_t)(r5) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000009u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1032;
L081f103a:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1042;
L081f103e:
    { int64_t _d = (int64_t)(r4) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f1042:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f1046:
    { int64_t _d = (int64_t)(r4) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f104a:
    r1 = 0x06022904u;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x000000F0u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f1054:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f1056:
    r0 = ext_081f0d24(r0, r1, r2, r3);
    goto L081f0ff0;
L081f105c:
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff0;
L081f1064:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1072;
L081f1068:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f106a:
    if (!fZ) goto L081f0ff0;
L081f106c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)r3;
    goto L081f0ff0;
L081f1072:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f107a;
L081f1076:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f107a:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1082;
L081f107e:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f1082:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f108a;
L081f1086:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f108a:
    { int64_t _d = (int64_t)(r5) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000009u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1086;
L081f108e:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1096;
L081f1092:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f1096:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f109a:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f109e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f75c4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r1 = 0x06022942u;
    r0 = 0x083393DCu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081f0ff0;
L081f10ba:
    r0 = ext_081effd4(r0, r1, r2, r3);
    r1 = 0x06022970u;
    *(volatile uint32_t *)((_frame + 960)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r5;
    r3 = r7;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f723c(r0, r1, r2, r3);
    r0 = ext_081f0142(r0, r1, r2, r3);
    if (r0 == 0) goto L081f10f8;
L081f10de:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1112;
L081f10e2:
    r0 = ext_081f75dc(r0, r1, r2, r3);
    if (r0 == 0) goto L081f1100;
L081f10e8:
    r0 = ext_081efecc(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f4d60(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081efeec(r0, r1, r2, r3);
L081f10f8:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
    goto L081f0ff0;
L081f1100:
    r1 = 0x060229B1u;
    r0 = 0x083393DCu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = ext_081f00a0(r0, r1, r2, r3);
    goto L081f10f8;
L081f1112:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1122;
L081f1116:
    r1 = 0x060229F6u;
    r0 = 0x083393DCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081f10f8;
L081f1122:
    r1 = 0x06022A2Fu;
    r0 = 0x083393DCu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L081f10f8;
L081f1130:
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff0;
L081f113a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f75c4(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_081effd4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f11da;
L081f114a:
    r0 = ext_081f00a0(r0, r1, r2, r3);
    r0 = ext_081eff34(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f116c;
L081f1156:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x7530u;
    }
    if (!fZ) {
        r1 = 0x9858u;
    }
    r0 = ext_081f4d3c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081f4cfc(r0, r1, r2, r3);
L081f116c:
    if (r6 == 0) goto L081f1172;
L081f116e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L081f1180;
L081f1172:
    r1 = 0x06022A74u;
    r0 = 0x083393DCu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r5;
L081f1180:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f1186:
    r0 = ext_081efecc(r0, r1, r2, r3);
    r4 = r0;
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r0;
    if (r0 != 0) goto L081f11ae;
L081f1192:
    r3 = r0;
    r2 = 0x081F0DB9u;
    r1 = 0x6D60u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Fu;
    r0 = ext_081f4c8c(r0, r1, r2, r3);
    if (r0 != 0) goto L081f11c2;
L081f11a4:
    r0 = *(volatile uint8_t *)((_frame + 991));
    r0 = ext_081efeec(r0, r1, r2, r3);
    goto L081f0ff0;
L081f11ae:
    r1 = 0x06022AC6u;
    r0 = 0x083393DCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)((_frame + 991));
    r0 = ext_081f4cfc(r0, r1, r2, r3);
    goto L081f0ff0;
L081f11c2:
    r1 = 0x06022B09u;
    r0 = 0x083393DCu;
    r2 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f0d24(r0, r1, r2, r3);
L081f11d4:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f11da:
    if (r6 == 0) goto L081f11e0;
L081f11dc:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r4 == 0) goto L081f11f4;
L081f11e0:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f11e8;
L081f11e4:
    r1 = 0x000000F4u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1054;
L081f11e8:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f11ee:
    r1 = 0x000000F4u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1056;
L081f11f4:
    r1 = 0x06022B4Cu;
    r0 = 0x083393DCu;
    r2 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L081f0ff0;
L081f1200:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f11d4;
    return r0;
}
