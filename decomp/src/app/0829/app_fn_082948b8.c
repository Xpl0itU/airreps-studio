/*
 * app_fn_082948B8 -- S865 stock function at 0x082948B8.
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
 * Joint steering drew 2 case(s) (2 passed) with assignments over ret0x8285a08, ret0x82943e8, ret0x8294d18; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 81 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082948b8__082948b8.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285acc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082943e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294d18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294d74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082948b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082948b8;
L082948b8:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    r8 = r2;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_08294d18(r0, r1, r2, r3);
    r7 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L082948de;
L082948d8:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082948f8;
L082948de:
    r2 = 0x082947F5u;
    r0 = *(volatile uint32_t *)((_frame + 988));
    r1 = r6;
    r0 = ext_08285a08(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08294900;
L082948ec:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r4 = 0x03FFFFF1u;
    r0 = ext_08294d74(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L082948f8:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08294900:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r8;
    r0 = ext_082943e8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    if (r0 == 0) goto L08294922;
L08294912:
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08294922;
L08294916:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    r0 = r3;
    r0 = ext_08285acc(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
    goto L082948d8;
L08294922:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082948d8;
    return r0;
}
