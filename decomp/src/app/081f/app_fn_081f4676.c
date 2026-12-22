/*
 * app_fn_081F4676 -- S865 stock function at 0x081F4676.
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
 * Joint steering drew 2 case(s) (2 passed) with assignments over arg0, ret0x81ed0f0, ret0x81ed7a8, ret0x81f0178; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 37 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081f4676__081f4676.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed10c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed7a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f45ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f4676(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f4676;
L081f4676:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r3;
    r0 = ext_081ed0f0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f46aa;
L081f468c:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r6 == 0) goto L081f46c4;
L081f4696:
    if (r5 == 0) goto L081f46c4;
L081f4698:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r2 = 0x00000006u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    r1 = r6;
L081f46a4:
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
L081f46aa:
    r1 = r4;
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f45ac(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L081f46be;
L081f46b6:
    if (r4 == 0) goto L081f46be;
L081f46b8:
    r0 = r4;
    r0 = ext_081ed10c(r0, r1, r2, r3);
L081f46be:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f46c4:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000007u;
    r0 = ext_081f0178(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f46aa;
L081f46d0:
    r0 = *(volatile uint8_t *)((_frame + 1007));
    r0 = ext_081ed7a8(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f46aa;
L081f46de:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    goto L081f46a4;
    return r0;
}
