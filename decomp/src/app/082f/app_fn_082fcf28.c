/*
 * app_fn_082FCF28 -- S865 stock function at 0x082FCF28.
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
 * Joint steering drew 5 case(s) (5 passed) with assignments over arg0, glob0x14208d18; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 117 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082fcf28__082fcf28.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f91f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9218(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082fcf28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082fcf28;
L082fcf28:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082f91f0(r0, r1, r2, r3);
    r3 = 0x14208D18u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L082fcf3c;
L082fcf36:
    if (r4 != 0) goto L082fcf44;
L082fcf38:
    r2 = 0x082F94C1u;
L082fcf3a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L082fcf3c:
    r0 = ext_082f9218(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fcf5c;
L082fcf44:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fcf4c;
L082fcf48:
    r2 = 0x082F7FEDu;
    goto L082fcf3a;
L082fcf4c:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fcf54;
L082fcf50:
    r2 = 0x082F7847u;
    goto L082fcf3a;
L082fcf54:
    r0 = ext_082f9218(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L082fcf5c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
