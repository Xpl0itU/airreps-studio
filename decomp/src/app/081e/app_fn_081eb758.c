/*
 * app_fn_081EB758 -- S865 stock function at 0x081EB758.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x81fd440; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081eb758__081eb758.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081eaea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd87c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081eb758(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081eb758;
L081eb758:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = 0x081EB411u;
    r1 = 0x00000300u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081eb782;
L081eb76e:
    r1 = 0x0601FEFCu;
    r0 = 0x08338DD8u;
    r4 = 0x03FFFFF1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L081eb77e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081eb782:
    r0 = ext_081eaea8(r0, r1, r2, r3);
    r2 = 0x00000400u;
    r1 = r4;
    r0 = 0x142309CCu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x14206F70u;
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa474(r0, r1, r2, r3);
    r1 = 0x081EB2CDu;
    r4 = r0;
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff274(r0, r1, r2, r3);
    r0 = 0x081EB3B5u;
    r0 = ext_081ff7b8(r0, r1, r2, r3);
    r0 = 0x0830EE74u;
    r0 = ext_081fd87c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L081eb77e;
    return r0;
}
