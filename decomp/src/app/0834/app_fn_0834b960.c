/*
 * app_fn_0834b960 -- S865 stock function at 0x0834B960.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 16/16 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834b960__0834b960.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834b960(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834b960;
L0834b960:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142451B4u;
    r5 = r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r6 = r1;
    if ((!fZ && (fN == fV))) goto L0834b97a;
L0834b972:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L0834b97a;
L0834b978:
    if (r5 != 0) goto L0834b986;
L0834b97a:
    r1 = 0x08330E9Eu;
    r0 = 0x0832E881u;
    r2 = 0x15DEu;
    r0 = ext_08366848(r0, r1, r2, r3);
L0834b986:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 & 0xFFFFu;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    lr_ = 0x142451B4u;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = 0x00000000u - r1;
    }
    if ((fZ || (fN != fV))) {
        r1 = r1 & 0xFFFFu;
    }
    r3 = r4 - r6;
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r1);
    r3 = r3 + 0x00000001u;
    r0 = r7;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0xFFFFFFFFu;
    }
    if ((!fZ && (fN == fV))) {
        r12 = 0x00000001u;
    }
    r3 = r3 & 0xFFu;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0834b9b2:
    if (r3 != 0) goto L0834ba1c;
L0834b9b4:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0834b9c6;
L0834b9b8:
    r0 = r0 + r6;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = (uint32_t)(r4 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r4 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r4);
    r0 = r0 - r4 * r3;
    r0 = r0 & 0xFFu;
L0834b9c6:
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x000000FFu;
    }
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834b9d0:
    r11 = r10 + r8;
    r9 = (uint32_t)(r4 == 0 ? 0 : ((int32_t)r11 == (-2147483647 - 1) && (int32_t)r4 == -1) ? (-2147483647 - 1) : (int32_t)r11 / (int32_t)r4);
    r9 = r11 - r4 * r9;
    r9 = r9 + lr_;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 68));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834b9f6;
L0834b9ea:
    r8 = r8 + r12;
    r8 = (uint32_t)((int32_t)(r8 << 24) >> 24);
L0834b9f0:
    r7 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r7)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834b9d0;
L0834b9f6:
    { int64_t _d = (int64_t)(r6) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r7)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834b9b4;
L0834b9fa:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r0 + r4;
    r2 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r2 = r2 & 0xFFu;
    r0 = r5 * r2 + r0;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (uint32_t)(r4 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r4 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r4);
    r0 = r0 - r4 * r8;
    r0 = r0 & 0xFFu;
    if (!fC) goto L0834b9b4;
L0834ba16:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    goto L0834b9b2;
L0834ba1c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r2;
    r10 = r0 + r4;
    goto L0834b9f0;
    return r0;
}
