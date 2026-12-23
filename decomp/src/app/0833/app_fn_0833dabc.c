/*
 * app_fn_0833dabc -- S865 stock function at 0x0833DABC.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GE run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0833dabc__0833dabc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833dabc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833dabc;
L0833dabc:
    r3 = r0;
    *(uint32_t *)(_frame + 1020) = r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    r0 = r1;
    if (r2 == 0) goto L0833dae2;
L0833dac6:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r4 = r4 + r2;
    { int64_t _d = (int64_t)(r4) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r1)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r4;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r1;
    }
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L0833dae2:
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
