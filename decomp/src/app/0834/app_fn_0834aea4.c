/*
 * app_fn_0834aea4 -- S865 stock function at 0x0834AEA4.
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
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834aea4__0834aea4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834aea4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834aea4;
L0834aea4:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0xB0010000u;
    r7 = 0x0FFFFFFCu;
L0834aeaa:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 260));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 264));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 260));
    r5 = (r5 & r7);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & r7);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 & 0xFFFFu;
    if (!fZ) goto L0834aeaa;
L0834aec0:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r3 = r3 + r5;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r2 = r2 + r1;
    r2 = r2 + r4;
    r2 = r2 & 0xFFFFu;
    r1 = 0x09C3u;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 - 0x000009C4u;
    }
    if ((fC && !fZ)) {
        r3 = r3 + 0x00000004u;
    }
    if ((!fC || fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint16_t)r2;
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint16_t)r2;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    }
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
