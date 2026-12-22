/*
 * app_fn_08218EA0 -- S865 stock function at 0x08218EA0.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x8297eb4; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08218ea0__08218ea0.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9aec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9af4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297eb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08218ea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08218ea0;
L08218ea0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + r2;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_081d9aec(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r0 = ext_081d9b98(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r0 = ext_081d9af4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_081d9b14(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = ext_08297eb4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r1 = 0x0607C1A5u;
    r6 = 0x03FFFFF2u;
    r4 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000033u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6;
L08218ee6:
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218f00;
L08218eea:
    { int64_t _d = (int64_t)(r4) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r7)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08218efc;
L08218eee:
    r1 = 0x0607C1FFu;
    r2 = 0x039Eu;
    r0 = r1 + 0x00000047u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08218efc:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08218f00:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    if (fZ) goto L08218eea;
L08218f04:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309510(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = ext_08297eb4(r0, r1, r2, r3);
    r4 = r0;
    goto L08218ee6;
    return r0;
}
