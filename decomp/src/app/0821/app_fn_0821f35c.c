/*
 * app_fn_0821f35c -- S865 stock function at 0x0821F35C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 27/27 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0821f35c__0821f35c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ebec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821edf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821f35c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821f35c;
L0821f35c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r7 = r1;
    *(volatile uint32_t *)((_frame + 979)) = (uint32_t)r3;
    r5 = r0;
    if (r0 == 0) goto L0821f3d8;
L0821f372:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
L0821f374:
    r1 = 0x06082A69u;
    r0 = 0x08338C88u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = 0x14233CC4u;
    r9 = 0x1423469Cu;
    r10 = 0x06082ABDu;
    r11 = 0x08338C88u;
    r0 = ext_0821ec18(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r4;
L0821f396:
    { int64_t _d = (int64_t)(r6) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Bu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6 + 0xFFFFFFFFu;
    if (!fZ) goto L0821f3dc;
L0821f39e:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821f3c6;
L0821f3aa:
    r0 = r1;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r0 = ext_0821ebec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 960));
    r0 = r1;
    r0 = ext_0821ec58(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 960));
    r3 = 0x1423469Cu;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_0821edf4(r0, r1, r2, r3);
L0821f3c6:
    r5 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x000000FCu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821f3cc:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821f462;
L0821f3d0:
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
L0821f3d8:
    r3 = r0;
    goto L0821f374;
L0821f3dc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    if (r2 == 0) goto L0821f408;
L0821f3e2:
    if (r5 != 0) goto L0821f3f6;
L0821f3e4:
    if (r7 == 0) goto L0821f412;
L0821f3e6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r2 = (r2 & ~r7);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r2;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r1;
    goto L0821f414;
L0821f3f6:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821f3e4;
L0821f408:
    { uint64_t _s = (uint64_t)(r4) + (0x000000FCu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000FCu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r9 = r9 + 0x00000001u;
    goto L0821f396;
L0821f412:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r7;
L0821f414:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821f408;
L0821f41a:
    r1 = 0x1423469Cu;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821f41e:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & 0x000000FFu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    if (!fZ) goto L0821f452;
L0821f42a:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821f440;
L0821f430:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r10;
    *(volatile uint32_t *)((_frame + 952)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r0 = r11;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0821f440:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r2;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r3;
    goto L0821f408;
L0821f452:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = r0 + 0xFFFFFFFFu;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r0;
    }
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0821f41e;
L0821f462:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821f48a;
L0821f468:
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 & 0xFFu;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r0 = ext_0821ebec(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4);
    r0 = ext_0821ec58(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4);
    r3 = r6 * r4 + r8;
    r2 = 0x000000FCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821edf4(r0, r1, r2, r3);
L0821f48a:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0821f3cc;
    return r0;
}
