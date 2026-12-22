/*
 * app_fn_0826F6B4 -- S865 stock function at 0x0826F6B4.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x826e568, ret0x826ea28; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0826f6b4__0826f6b4.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826e568(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e5f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ea28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08270990(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826f6b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826f6b4;
L0826f6b4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0826ea28(r0, r1, r2, r3);
    if (r0 != 0) goto L0826f6d2;
L0826f6c6:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L0826f6cc:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826f6d2:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = r5;
    r0 = ext_0826e568(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L0826f6e8;
L0826f6e0:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF2u;
    goto L0826f6cc;
L0826f6e8:
    r1 = r4;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 2;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = 0x0826E915u;
    { int64_t _d = (int64_t)(r3) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r2;
    r2 = 0x20130000u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r6;
    r0 = r5;
    r0 = ext_0826e5f8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08270990(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0826f6cc;
    return r0;
}
