/*
 * app_fn_082F7EC0 -- S865 stock function at 0x082F7EC0.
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
 * Joint steering drew 5 case(s) (3 passed) with assignments over arg0, arg1, ret0x82357e4, ret0x82357ec; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 24 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082f7ec0__082f7ec0.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082357e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f7ec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f7ec0;
L082f7ec0:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r1;
    r0 = 0xE1F1u;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = ext_082357ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 996));
    if (r0 != 0) goto L082f7edc;
L082f7eda:
    if (r3 != 0) goto L082f7eea;
L082f7edc:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x06095ED8u;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
L082f7eea:
    r2 = *(volatile uint32_t *)((_frame + 992));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f7efe;
L082f7ef2:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r1 = 0x06095E76u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
L082f7efe:
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = 0xE1F1u;
    r0 = ext_082357e4(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L082f7f1c;
L082f7f0e:
    r1 = 0x06095E11u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
L082f7f18:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f7f1c:
    if (r5 == 0) goto L082f7f22;
L082f7f1e:
    r3 = *(volatile uint32_t *)((_frame + 1000));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
L082f7f22:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f7f18;
L082f7f26:
    r3 = *(volatile uint16_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r3) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000063u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000064u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    goto L082f7f18;
    return r0;
}
