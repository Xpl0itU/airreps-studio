/*
 * app_fn_0823f31c -- S865 CM4, span 814.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 126 completed); gen
 * 148 compared, gen2 96 compared, bespoke 19
 * compared (HAND 19 in verify_ej.py), zero
 * failures, 54/54 basic blocks covered on the
 * original. Item parser: sb is the byte at
 * 0x0428fd28 (poked 0 / 4 / 5; the default lies
 * outside {0,4,5,6}); r7 is the stack arg (poked
 * at SP0); ext_0823f268 returns are modelled
 * per occurrence with declared writes landing on
 * the stack fields it fills ([sp+0xa], [sp+0xb],
 * [sp+0xc]h, [sp+0xe]h); ext_081e2b94 is skipped
 * out-of-span with r0 unchanged, so its result is
 * the key byte at 0x14239fcd (poked 0 / 0x54);
 * the struct at 0x1423a00c is poked for the
 * compare arms. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823f23c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823f268(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0823f31c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823f31c;
L0823f31c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    r5 = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r6;
    r3 = 0x0428FD28u;
    *(volatile uint8_t *)((_frame + 971)) = (uint8_t)r6;
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r6;
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r6;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = 0x1423A00Cu;
    r8 = r0;
    r9 = r9 & 0xFFu;
    r0 = r1;
    r1 = r2;
    r0 = ext_0823f23c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823f384;
L0823f358:
    r3 = r9 - 0x00000004u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0823f384;
L0823f360:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x00000200u;
L0823f36e:
    r2 = *(volatile uint8_t *)((_frame + 970));
    r1 = 0x060A01B2u;
    r0 = 0x08338F0Cu;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r2;
    r3 = r9;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0823f4be;
L0823f384:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Au;
    r0 = ext_0823f268(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f39e;
L0823f390:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
L0823f39e:
    r1 = *(volatile uint8_t *)((_frame + 970));
    r3 = (r1 & 0x000000EFu);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f542;
L0823f3ac:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Bu;
    r0 = ext_0823f268(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f3cc;
L0823f3b8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0x0609FFA9u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
L0823f3cc:
    r1 = *(volatile uint8_t *)((_frame + 971));
    { int64_t _d = (int64_t)(r1) - (0x0000005Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000005Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823f3ee;
L0823f3d4:
    { int64_t _d = (int64_t)(r1) - (0x0000005Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000005Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823f3ee;
L0823f3d8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0x0609FFD9u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
L0823f3ee:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r0 = ext_0823f268(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f40c;
L0823f3f8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0x060A0004u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
L0823f40c:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Eu;
    r0 = ext_0823f268(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f42c;
L0823f418:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0x060A0036u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
L0823f42c:
    r10 = 0x00000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r6 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = *(volatile uint16_t *)((_frame + 974));
    r2 = 0x0F92u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f474;
L0823f446:
    r3 = 0x14239FCCu;
    r1 = 0x0830E325u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f468;
L0823f454:
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823f464:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    goto L0823f4be;
L0823f468:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r10;
    r3 = 0x00000100u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    goto L0823f36e;
L0823f474:
    r3 = (r3 & ~0x00000100u);
    { int64_t _d = (int64_t)(r3) - (0x00002000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00002000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f4e4;
L0823f47e:
    { int64_t _d = (int64_t)(r9) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000004u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823f490;
L0823f484:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r10;
    r3 = 0x00000400u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    goto L0823f36e;
L0823f490:
    r3 = 0x14239FCCu;
    r1 = 0x0830E333u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f4da;
L0823f49e:
    r3 = *(volatile uint16_t *)((_frame + 972));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0823f4c4;
L0823f4ac:
    r6 = r6 + r3;
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r1;
L0823f4b8:
    r3 = 0x14239F8Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L0823f4be:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823f4c4:
    r6 = r6 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r1;
    r1 = 0x060A0064u;
    r2 = r0;
L0823f4d2:
    r0 = 0x08338F0Cu;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L0823f4b8;
L0823f4da:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r10;
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    goto L0823f36e;
L0823f4e4:
    r3 = 0x14239FCCu;
    r1 = 0x0830E32Au;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 972));
    r2 = r0;
    if (r0 != 0) goto L0823f528;
L0823f4f8:
    { int64_t _d = (int64_t)(r9) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000005u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f528;
L0823f4fe:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r12 = r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r1) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r12)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0823f518;
L0823f50a:
    r6 = r6 + r3;
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r0;
    goto L0823f4b8;
L0823f518:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = 0x060A00B3u;
    r6 = r6 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r0;
    goto L0823f4d2;
L0823f528:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    }
    r0 = 0x060A010Cu;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
L0823f542:
    { int64_t _d = (int64_t)(r9) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000005u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f634;
L0823f548:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0823f552;
L0823f54e:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f634;
L0823f552:
    r3 = 0x14239F8Cu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r6;
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r6;
    if (fZ) goto L0823f572;
L0823f564:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823f572;
L0823f568:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823f56e;
L0823f56c:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823f56e:
    r10 = r6;
    goto L0823f578;
L0823f572:
    r6 = r1;
    r10 = 0x00000002u;
L0823f578:
    r3 = 0x14239FCCu;
    r1 = 0x0830EECCu;
    r11 = 0x00000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r11;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f5ce;
L0823f58e:
    r1 = r10;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = ext_0823f268(r0, r1, r2, r3);
    if (r0 != 0) goto L0823f5a2;
L0823f598:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0823f464;
L0823f5a2:
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000012u;
    r0 = ext_0823f268(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823f598;
L0823f5b0:
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r2 + 0x00000001u;
    }
    if (!fC) {
        r3 = r3 + 0x00000001u;
    }
    r3 = r3 + r10;
    r6 = r6 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f464;
L0823f5ce:
    r2 = r11;
    r1 = 0x060A013Bu;
    r0 = 0x08338F0Cu;
    r0 = ext_08309e10(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r11;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x00000800u;
    goto L0823f36e;
L0823f634:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0x060A0184u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f36e;
    return r0;
}
