/*
 * app_fn_0821BFC4 -- S865 stock function at 0x0821BFC4.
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
 * Joint steering drew 3 case(s) (3 passed) with assignments over nest1:24:0; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 84 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0821bfc4__0821bfc4.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821bdb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08222100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08222148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821bfc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821bfc4;
L0821bfc4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r5) - (0x04000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x04000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r1;
    if (!fZ) goto L0821bff8;
L0821bfd2:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0821bdb0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08222148(r0, r1, r2, r3);
L0821bfe2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = 0x0607EB5Bu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 1000)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821bff8:
    { int64_t _d = (int64_t)(r5) - (0x02000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x02000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821c00e;
L0821bffe:
    r0 = r4;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821bdb0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08222100(r0, r1, r2, r3);
    goto L0821bfe2;
L0821c00e:
    { int64_t _d = (int64_t)(r5) - (0x03000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x03000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821bfe2;
L0821c014:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0821bdb0(r0, r1, r2, r3);
    goto L0821bfe2;
    return r0;
}
