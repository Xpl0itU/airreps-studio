/*
 * app_fn_081EBE20 -- S865 stock function at 0x081EBE20.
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
 * Joint steering drew 2 case(s) (2 passed) with assignments over arg0, glob0x14230e18, ret0x81ed13c, ret0x81ed15c; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 114 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081ebe20__081ebe20.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed13c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed15c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ebe20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ebe20;
L081ebe20:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    if (r0 == 0) goto L081ebe88;
L081ebe26:
    r5 = 0x14230E18u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r0 != 0) goto L081ebe3e;
L081ebe2c:
    r1 = 0x06020811u;
    r2 = 0x0387u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ebe3c:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ebe3e:
    r0 = ext_081ed13c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if ((!fC || fZ)) goto L081ebe66;
L081ebe48:
    r3 = r0;
    r1 = 0x0602087Eu;
    r0 = 0x083393DCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Du)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ebe66;
L081ebe58:
    r1 = 0x060208CCu;
    r2 = 0x038Eu;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ebe66:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r6;
    r0 = ext_081ed15c(r0, r1, r2, r3);
    r4 = (r0 ^ 0x00000001u);
    r4 = r4 & 0xFFu;
    if (r0 != 0) goto L081ebe84;
L081ebe76:
    r1 = 0x06020948u;
    r2 = 0x0391u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ebe84:
    r0 = r4;
    goto L081ebe3c;
L081ebe88:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ebe3c;
    return r0;
}
