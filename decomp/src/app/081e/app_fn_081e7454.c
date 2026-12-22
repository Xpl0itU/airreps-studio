/*
 * app_fn_081E7454 -- S865 stock function at 0x081E7454.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x81e69b4; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 36 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081e7454__081e7454.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e60e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6128(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e61a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e61f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e69b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e7454(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e7454;
L081e7454:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r3;
    r5 = r0;
    r6 = r1;
    r7 = r2;
    r9 = *(volatile uint32_t *)((_frame + 1024));
    r0 = ext_081e60e0(r0, r1, r2, r3);
    r0 = ext_081e61a8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 968)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r2 = r7;
    r3 = r8;
    r1 = r6;
    r0 = r5;
    r0 = ext_081e69b4(r0, r1, r2, r3);
    r3 = 0xDEADBEEFu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L081e74a0;
L081e748c:
    r0 = ext_081e61f0(r0, r1, r2, r3);
    r0 = ext_081e6128(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
L081e7498:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e74a0:
    r0 = ext_081e61f0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 968)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r9;
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = ext_081e6ec0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_081e6128(r0, r1, r2, r3);
    goto L081e7498;
    return r0;
}
