/*
 * app_fn_082374cc -- S865 stock function at 0x082374CC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082374cc__082374cc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d99d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9a52(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9aba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9ce4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081da674(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082374cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082374cc;
L082374cc:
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
    r4 = r0;
    r7 = r1;
    r0 = ext_081d9b0c(r0, r1, r2, r3);
    r8 = r0;
    if (r4 != 0) goto L082374e6;
L082374dc:
    r0 = 0xFFFFFFFFu;
L082374e0:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082374e6:
    r0 = ext_081d99d0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082374dc;
L082374ee:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = ext_081df5ce(r0, r1, r2, r3);
    r10 = 0x00000003u;
    r9 = r0;
L082374fc:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = _res;
    if (fZ) goto L08237504;
L08237502:
    if (r7 != 0) goto L08237528;
L08237504:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081da674(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082374e0;
L0823750e:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d9ce4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x8606u;
    r2 = r3;
    r1 = r3;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082374e0;
L08237528:
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976);
    r0 = r8;
    r0 = ext_081d9a52(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)((_frame + 980));
    r0 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r5 = r7;
    }
    r0 = ext_081df5ce(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r2 + r0;
    r3 = r3 + r9;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    if ((!fC || fZ)) goto L08237596;
L08237554:
    r6 = r6 + r9;
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = r6;
    r11 = r5 - r6;
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r9;
    r2 = r11;
    r1 = r9;
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0823756e:
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x1423557Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = r4 + r5;
    if (r3 == 0) goto L0823758a;
L0823757a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    r1 = *(volatile uint32_t *)((_frame + 976));
    r2 = r5;
    r1 = r1 + r3;
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0823758a:
    r1 = r5;
    r0 = r8;
    r0 = ext_081d9aba(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082374fc;
L08237596:
    r2 = r5;
    r0 = r4;
    goto L0823756e;
    return r0;
}
