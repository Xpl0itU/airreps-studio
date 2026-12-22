/*
 * app_fn_0827D38C -- S865 stock function at 0x0827D38C.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over fld0:64, fld0:77, ret0x827d05c; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 45 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0827d38c__0827d38c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827d05c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827d38c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827d38c;
L0827d38c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    r5 = r0;
    r6 = r1;
L0827d396:
    if (r4 != 0) goto L0827d39e;
L0827d398:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r4;
    r0 = r4;
    goto L0827d3ac;
L0827d39e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827d3b0;
L0827d3a8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827d3ac:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827d3b0:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 77));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 74));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827d3a8;
L0827d3be:
    r2 = r4 + 0x0000001Cu;
    r0 = r4 + 0x00000018u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r0 = ext_08281b4c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = r5;
    r0 = ext_0827d05c(r0, r1, r2, r3);
    if (r0 != 0) goto L0827d3ee;
L0827d3e8:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r6 = r0;
    goto L0827d396;
L0827d3ee:
    r2 = 0x03FFFFF2u;
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r3;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    goto L0827d3ac;
    return r0;
}
