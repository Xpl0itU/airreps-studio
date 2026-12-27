/*
 * app_fn_0826EBA0 -- S865 stock function at 0x0826EBA0.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x826ea28, ret0x8282f54; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0826eba0__0826eba0.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826e720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ea28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08270990(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282f24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826eba0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826eba0;
L0826eba0:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0826ea28(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0826ebc0;
L0826ebb4:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L0826ebba:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826ebc0:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x0000001Du);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000001Du) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = r7;
    r0 = r5 + 0x00000009u;
    r0 = ext_08282f24(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08282f54(r0, r1, r2, r3);
    r2 = 0x0826E915u;
    r3 = 0x20050000u;
    if (r0 == 0) goto L0826ec08;
L0826ebe2:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r2;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826ebf2:
    r1 = r4;
    r0 = r6;
    r0 = ext_0826e720(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08270990(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0826ebba;
L0826ec08:
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r2;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000015u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826ebf2;
    return r0;
}
