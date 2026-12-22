/*
 * app_fn_081ED944 -- S865 stock function at 0x081ED944.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over arg0, ret0x81ec274; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081ed944__081ed944.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec3e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ed944(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ed944;
L081ed944:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ed9a2;
L081ed962:
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0830EFC4u;
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 944);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r0 = ext_081ec274(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081ed99c;
L081ed982:
    r1 = r0;
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 976)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r4;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r5;
    r0 = ext_081ec3e8(r0, r1, r2, r3);
    r4 = r0;
L081ed99c:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ed9a2:
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ed99c;
    return r0;
}
