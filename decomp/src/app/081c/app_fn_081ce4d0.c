/*
 * app_fn_081ce4d0 -- S865 stock function at 0x081CE4D0.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, 2026-12-25): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081ce4d0__081ce4d0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309dd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ce4d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ce4d0;
L081ce4d0:
    r3 = 0x14206D4Cu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = (r0 ^ 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    /* OZ P1-G fix (ASM-AUDIT-P1F record 1, item (a)): stock
     * never returns -- the sole exit is b.w 0x08309DD0 with
     * r0 = the toggled byte, r1/r2 = entry a1/a2 and
     * r3 = 0x14206D4C. Restored as a tail call. */
    return ext_08309dd0(r0, r1, r2, r3);
    return r0;
}
