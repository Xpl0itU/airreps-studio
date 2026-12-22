/*
 * app_fn_082492F8 -- S865 stock function at 0x082492F8.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x8249698; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 82 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082492f8__082492f8.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08240758(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082492b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249698(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082492f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082492f8;
L082492f8:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000007u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r7;
    r5 = r0;
    r0 = ext_08249698(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08249330;
L08249310:
    r2 = r0;
    r1 = 0x060A3DB9u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r5;
    r0 = r5;
    r0 = ext_08240758(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r4;
    r1 = r4;
    r0 = 0x00000013u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
L0824932c:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08249330:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r3 = *(volatile uint8_t *)((_frame + 999));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824932c;
L0824933a:
    r1 = 0x060A3E0Fu;
    r0 = 0x08339008u;
    r2 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 999));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_082492b8(r0, r1, r2, r3);
    goto L0824932c;
    return r0;
}
