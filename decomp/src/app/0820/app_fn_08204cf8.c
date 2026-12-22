/*
 * app_fn_08204CF8 -- S865 stock function at 0x08204CF8.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x81e63e0; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08204cf8__08204cf8.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08204cf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08204cf8;
L08204cf8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x06064B71u;
    r0 = 0x08338C6Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 992);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = 0x1855u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08204d2a;
L08204d1a:
    r0 = 0x08338C6Cu;
    r1 = 0x06064BC3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L08204d26:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08204d2a:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = 0x1423250Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = ext_08204178(r0, r1, r2, r3);
    r0 = 0x08338C6Cu;
    r1 = 0x06064C04u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    goto L08204d26;
    return r0;
}
