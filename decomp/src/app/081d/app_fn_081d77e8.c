/*
 * app_fn_081D77E8 -- S865 stock function at 0x081D77E8.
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
 * Joint steering drew 2 case(s) (2 passed) with assignments over glob0x1420a078, glob0x1420a079; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 99 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081d77e8__081d77e8.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d77e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d77e8;
L081d77e8:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1420A078u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7862;
L081d77f4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 996)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0600A324u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r1 = 0x0600A38Au;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    if (r2 == 0) goto L081d7858;
L081d7842:
    r3 = (r3 | 0x00000004u);
    r1 = 0x0600A3F0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d784c:
    r0 = 0x08339318u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
L081d7858:
    r3 = (r3 & ~0x00000004u);
    r1 = 0x0600A431u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r3;
    goto L081d784c;
L081d7862:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
