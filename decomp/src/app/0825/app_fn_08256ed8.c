/*
 * app_fn_08256ed8 -- S865 stock function at 0x08256ED8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08256ed8__08256ed8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08256e44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08256ed8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08256ed8;
L08256ed8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r1;
    r1 = 0x1423B170u;
    r10 = r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r2) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000009u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r6 = r3;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    if ((!fC || fZ)) goto L08256f08;
L08256ef0:
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338F98u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x060B2E49u;
    r3 = r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08256f02:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08256f08:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08256f68;
L08256f0c:
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r8;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060B2E9Fu;
    r0 = 0x08338F98u;
    *(volatile uint32_t *)((_frame + 960)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r2;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r12 = 0x1423B058u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r4 = r7;
    lr_ = 0x0000001Cu;
L08256f30:
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08256f4a;
L08256f34:
    r3 = r10;
    r0 = r6 & 0xFFu;
    r2 = r9;
    r1 = r8;
    r0 = ext_08256e44(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08256f02;
L08256f4a:
    r11 = r4 + 0xFFFFFFFFu;
    r5 = lr_ * r11 + r12;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 12);
    r5 += 16;
    r4 = lr_ * r4 + r12;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12) = r3;
    r4 += 16;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r2;
    r4 = r11 & 0xFFu;
    goto L08256f30;
L08256f68:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08256f02;
    return r0;
}
