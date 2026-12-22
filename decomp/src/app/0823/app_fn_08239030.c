/*
 * app_fn_08239030 -- S865 stock function at 0x08239030.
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
 * Joint steering drew 4 case(s) (4 passed) with assignments over glob0x14235d54, glob0x14235d58, glob0x14235d5c, glob0x14235d60; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 143 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08239030__08239030.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_083093b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a160(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08239030(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08239030;
L08239030:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = 0x14235D54u;
    r4 = 0x14235D58u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r7 = r0;
    r6 = r1;
    if (r5 != 0) goto L0823906e;
L08239044:
    r2 = r5;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083093b0(r0, r1, r2, r3);
    r3 = 0x14235D68u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x083157BCu;
    r0 = 0x082391B1u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r5;
    r3 = r5;
    r2 = 0x00000280u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4)) + 4) = r5;
    r0 = ext_0830a160(r0, r1, r2, r3);
L0823906e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L0823907c;
L08239072:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 == 0) goto L0823908e;
L08239076:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r3 != 0) goto L08239092;
L0823907a:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823907c:
    r2 = 0x14235D48u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2))) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2))) = (uint32_t)r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08239088:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823908e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823907c;
L08239092:
    r0 = 0xFFFFFFFFu;
    goto L08239088;
    return r0;
}
