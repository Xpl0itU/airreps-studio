/*
 * app_fn_08218DF0 -- S865 stock function at 0x08218DF0.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FX, formed-input at stratum scale):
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
 * Joint steering drew 4 case(s) (4 passed) with assignments over fld0:10, ptrarg0=NULL, ret0x82175c0, ret0x8218d80; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 83 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08218df0__08218df0.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082175c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08218df0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08218df0;
L08218df0:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    if (r0 != 0) goto L08218e04;
L08218df6:
    r1 = 0x0607C07Cu;
    r2 = 0x00000370u;
    r0 = r1 + 0x00000047u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08218e04:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r4 = (r4 & 0x00000002u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218e44;
L08218e0c:
    r0 = r5;
    r0 = ext_08218d80(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08218e44;
L08218e16:
    r1 = r0;
    r0 = r5;
    r0 = ext_082175c0(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08218e2a;
L08218e22:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 128)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 127)) = (uint8_t)r4;
L08218e2a:
    *(volatile uint32_t *)((_frame + 996)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x0607C0C7u;
    r0 = 0x08339484u;
    r3 = r5;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08218e44:
    r6 = 0x03FFFFF1u;
    goto L08218e2a;
    return r0;
}
