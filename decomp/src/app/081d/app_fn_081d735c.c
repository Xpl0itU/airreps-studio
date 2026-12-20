/*
 * app_fn_081d735c -- S865 stock function at 0x081D735C.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FR run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 19/19 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d735c__081d735c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d735c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d735c;
L081d735c:
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d73d2;
L081d7360:
    if ((fC && !fZ)) goto L081d739a;
L081d7362:
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d7390;
L081d7366:
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d73ce;
L081d736a:
    switch (r0) {
    case 0: goto L081d73ca;
    case 1: goto L081d73ca;
    case 2: goto L081d73d2;
    case 3: goto L081d73d2;
    case 4: goto L081d73d6;
    case 5: goto L081d73d6;
    case 6: goto L081d73ce;
    case 7: goto L081d73ce;
    case 8: goto L081d73ca;
    case 9: goto L081d73ca;
    case 10: goto L081d73d2;
    case 11: goto L081d73d2;
    case 12: goto L081d73d6;
    case 13: goto L081d73d6;
    case 14: goto L081d73ce;
    case 15: goto L081d73ce;
    case 16: goto L081d73ca;
    case 17: goto L081d73ce;
    case 18: goto L081d73ce;
    case 19: goto L081d73ce;
    case 20: goto L081d73ce;
    case 21: goto L081d73ce;
    case 22: goto L081d73ce;
    case 23: goto L081d73ce;
    case 24: goto L081d73ce;
    case 25: goto L081d73ce;
    case 26: goto L081d73ce;
    case 27: goto L081d73ce;
    case 28: goto L081d73ce;
    case 29: goto L081d73ce;
    case 30: goto L081d73ce;
    case 31: goto L081d73ce;
    case 32: goto L081d73ca;
    default: return r0; }
L081d7390:
    { int64_t _d = (int64_t)(r0) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000030u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d7392:
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (fZ) {
        r0 = 0x00000002u;
    }
    return r0;
L081d739a:
    { int64_t _d = (int64_t)(r0) - (0x000000A0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000A0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d73d2;
L081d739e:
    if ((fC && !fZ)) goto L081d73be;
L081d73a0:
    { int64_t _d = (int64_t)(r0) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000060u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d73d6;
L081d73a4:
    if ((fC && !fZ)) goto L081d73b0;
L081d73a6:
    { int64_t _d = (int64_t)(r0) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000050u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (fZ) {
        r0 = 0x00000004u;
    }
    return r0;
L081d73b0:
    r0 = (r0 & 0x000000EFu);
    r3 = r0 - 0x00000080u;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    return r0;
L081d73be:
    r3 = (r0 & 0x000000EFu);
    { int64_t _d = (int64_t)(r3) - (0x000000C0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d73d6;
L081d73c6:
    { int64_t _d = (int64_t)(r0) - (0x000000B0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000B0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7392;
L081d73ca:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081d73ce:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081d73d2:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081d73d6:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
