/*
 * app_fn_08262b5c -- S865 stock function at 0x08262B5C. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * cwork/fp-band1/sim/fn_08262b5c__08262b5c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08262b5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08262b5c;
L08262b5c:
    r3 = 0x142404C2u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 == 0) goto L08262b6c;
L08262b62:
    r1 = 0x060BF3FFu;
    r0 = 0x08338C18u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08262b6c:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 3));
    r2 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r0 = (uint32_t)_ea;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    return r0;
    return r0;
}
