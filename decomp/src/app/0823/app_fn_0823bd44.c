/*
 * app_fn_0823BD44 -- S865 stock function at 0x0823BD44.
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
 * Joint steering drew 3 case(s) (3 passed) with assignments over arg0, ret0x823bb20, ret0x823bc10, ret0x823bcd0; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 38 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0823bd44__0823bd44.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bac8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bad0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bc10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bcd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bcf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823bd44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823bd44;
L0823bd44:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r7 = r2;
    r5 = r3;
    r4 = r0;
    if (r0 == 0) goto L0823bd98;
L0823bd52:
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0823bac8(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0823bb20(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0823bd8c;
L0823bd66:
    r2 = r7;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0823bc10(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0823bd8c;
L0823bd74:
    r2 = *(volatile uint32_t *)((_frame + 1024));
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0823bcd0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0823bd8c;
L0823bd82:
    r1 = *(volatile uint32_t *)((_frame + 1028));
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0823bcf0(r0, r1, r2, r3);
    r4 = r0;
L0823bd8c:
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0823bad0(r0, r1, r2, r3);
L0823bd92:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823bd98:
    r4 = 0xFFFFAF00u;
    goto L0823bd92;
    return r0;
}
