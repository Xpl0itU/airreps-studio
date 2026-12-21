/*
 * app_fn_081d4bc8 -- S865 stock function at 0x081D4BC8.
 *
 * C conversion (Task FV, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FV run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Winning candidate source: gen_band — tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_081d4bc8__081d4bc8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d4bc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d4bc8;
L081d4bc8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    if (r1 == 0) goto L081d4be8;
L081d4bce:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Au;
    r2 = r1 * r0;
    r4 = (uint32_t)(r4 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r4 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r4);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r4 = r4 + 0x00000005u;
    }
    if ((fZ || (fN != fV))) {
        r4 = r4 - 0x00000005u;
    }
    r0 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r4 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r4 / (int32_t)r1);
L081d4be6:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d4be8:
    r0 = 0x08339318u;
    r2 = r1;
    r1 = 0x060083ADu;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = ext_081d0f54(r0, r1, r2, r3);
    r0 = r4;
    goto L081d4be6;
    return r0;
}
