/*
 * app_fn_081F01F4 -- S865 stock function at 0x081F01F4.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FY, r0-divergence conviction):
 * formed cases compared identical but the one-change-at-
 * a-time steering sweep could not draw the remaining
 * blocks. Task FZ widened the steering vocabulary to
 * JOINT values (tools/ft_formed.py): the predicates of
 * the branches gating each uncovered block were read off
 * the function's own compare instructions and solved
 * jointly over the derived structure's scalar fields,
 * globals, nested fields and scalar arguments, with
 * callee-return variation through the runner's call
 * model where an arm sits behind a call's return value.
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x81f0178; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081f01f4__081f01f4.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecfc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f01f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f01f4;
L081f01f4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r5;
    r0 = ext_081ecfc4(r0, r1, r2, r3);
    r1 = 0x060225F5u;
    r2 = r5;
    r4 = r0;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000027u;
    r0 = ext_081f0178(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L081f0238;
L081f021a:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r3;
    r3 = *(volatile uint8_t *)((_frame + 1007));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_081f7474(r0, r1, r2, r3);
    r1 = r0;
L081f0238:
    r0 = r1;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
