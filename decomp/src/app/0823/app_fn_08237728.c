/*
 * app_fn_08237728 -- S865 stock function at 0x08237728.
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
 * Joint steering drew 3 case(s) (3 passed) with assignments over ret0x82357e4, ret0x82357ec, ret0x8309830; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 106 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08237728__08237728.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d96b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08237728(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08237728;
L08237728:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = ext_082357ec(r0, r1, r2, r3);
    if (r0 != 0) goto L0823773e;
L0823773a:
    r3 = *(volatile uint32_t *)((_frame + 1004));
    if (r3 != 0) goto L0823774c;
L0823773e:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r1 = 0x0609A53Cu;
    r0 = 0x08339200u;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L0823774c:
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08237792;
L08237756:
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r1 = r0;
    r0 = r5;
    r0 = ext_082357e4(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L0823777c;
L08237764:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r1 = 0x0609A5C3u;
    r0 = 0x08339200u;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L08237772:
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
L08237778:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823777c:
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r0 = r4;
    r0 = ext_081d96b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r1 = r5;
    r0 = 0x00000054u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d9428(r0, r1, r2, r3);
    goto L08237772;
L08237792:
    r1 = 0x0609A649u;
    r2 = 0x000000CDu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000045u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L08237778;
    return r0;
}
