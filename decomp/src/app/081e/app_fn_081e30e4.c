/*
 * app_fn_081e30e4 -- S865 stock function at 0x081E30E4.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GC run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e30e4__081e30e4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e30e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e30e4;
L081e30e4:
    *(uint32_t *)(_frame + 1020) = r4;
    if (r1 == 0) goto L081e3114;
L081e30e8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r3 = r3 + r1;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    }
    if (fC) {
        r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    }
    if (!fC) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    }
    if (fC) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    }
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r3 + r4;
    }
    if (fC) {
        r3 = r3 + r1;
    }
    if (!fC) {
        r3 = r3 + r1;
    }
    if (fC) {
        r3 = r3 - r2;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r4 = *(volatile uint32_t *)((_frame + 1020));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r1;
    return r0;
L081e3114:
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
