/*
 * app_fn_083602b0 -- S865 stock function at 0x083602B0.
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
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_083602b0__083602b0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083602b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083602b0;
L083602b0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r5 + r0;
    r4 = 0x00000170u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r3 & 0xFFu;
    r3 = 0x04026C30u;
    r1 = 0x1654u;
    r4 = r4 * r2 + r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    { int64_t _d = (int64_t)(r6) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r1)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08360316;
L083602d4:
    r1 = 0x165Cu;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    { int64_t _d = (int64_t)(r6) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r1)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08360316;
L083602e0:
    r6 = 0x165Eu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r6));
    { int64_t _d = (int64_t)(r1) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r4)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000003u;
    }
    if (fZ) {
        r1 = 0x00000000u;
    }
L083602f0:
    r4 = 0x00000170u;
    r3 = r4 * r2 + r3;
    r2 = 0x16B9u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint8_t)r1;
    r2 = 0x16B8u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint8_t)r1;
    r2 = 0x16BCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint32_t)r0;
    r2 = 0x16EEu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint16_t)r1;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08360316:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083602f0;
    return r0;
}
