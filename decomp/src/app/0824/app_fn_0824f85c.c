/*
 * app_fn_0824F85C -- S865 stock function at 0x0824F85C.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ptrarg2=NULL; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 63 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0824f85c__0824f85c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824f6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251a5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824f85c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824f85c;
L0824f85c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    r5 = r0;
    r2 = r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Eu;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Fu;
    r0 = ext_08251a5c(r0, r1, r2, r3);
    if (r4 == 0) goto L0824f89c;
L0824f874:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
L0824f876:
    if (r4 == 0) goto L0824f8ac;
L0824f878:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r4;
    r0 = ext_0824f6e8(r0, r1, r2, r3);
    r5 = r0;
L0824f882:
    r0 = 0x08339008u;
    r1 = 0x060AAB84u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r4;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824f89c:
    r1 = *(volatile uint8_t *)((_frame + 1007));
    r0 = *(volatile uint8_t *)((_frame + 1006));
    r0 = ext_082536b0(r0, r1, r2, r3);
    r4 = r0;
    goto L0824f876;
L0824f8ac:
    r5 = r4;
    goto L0824f882;
    return r0;
}
