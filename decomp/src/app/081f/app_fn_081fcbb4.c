/*
 * app_fn_081FCBB4 -- S865 stock function at 0x081FCBB4.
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
 * Joint steering drew 2 case(s) (2 passed) with assignments over glob0x142319c4, ret0x81fca8c, ret0x8309850; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 114 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081fcbb4__081fcbb4.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fca8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fcbb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fcbb4;
L081fcbb4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142319C4u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r0;
    if (r2 != 0) goto L081fcbcc;
L081fcbbe:
    r1 = 0x06053896u;
    r0 = 0x08338D68u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fcbcc:
    r0 = ext_081fca8c(r0, r1, r2, r3);
    if (r0 == 0) goto L081fcbd6;
L081fcbd2:
    r0 = ext_081fcb78(r0, r1, r2, r3);
L081fcbd6:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r6;
    r2 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r6;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L081fcc12;
L081fcbec:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08309ea0(r0, r1, r2, r3);
    r3 = r6;
    r2 = r0;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r6;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309850(r0, r1, r2, r3);
    r1 = 0x060538D4u;
    r3 = r0;
    r0 = 0x08338D68u;
    r2 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fcc12:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
