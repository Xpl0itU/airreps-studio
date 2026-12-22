/*
 * app_fn_081E0B9C -- S865 stock function at 0x081E0B9C.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FV, band-4 dual-source probe):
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
 * Joint steering drew 5 case(s) (5 passed) with assignments over arg0, arg2, glob0x1420a900, glob0x1420aa1c, ret0x81e0b78; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 126 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081e0b9c__081e0b9c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e0b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e0b9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e0b9c;
L081e0b9c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r5;
    r4 = r2;
    if (r2 != 0) goto L081e0bfc;
L081e0ba8:
    r2 = 0x1420A904u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 280));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2 + 280)) + 4);
    r5 = (r5 | r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 276));
    r5 = (r5 | r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 272));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000002u);
    r5 = (r5 | r3);
    if (!fZ) goto L081e0c12;
L081e0bc6:
    r0 = ext_081e0b78(r0, r1, r2, r3);
    if (r0 == 0) goto L081e0bce;
L081e0bcc:
    if (r5 != 0) goto L081e0bf8;
L081e0bce:
    r3 = 0x1420A864u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 156));
    if (r4 != 0) goto L081e0c12;
L081e0bd6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 148));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 148)) + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 156)) = (uint8_t)r4;
    r0 = ext_08308e80(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r2 = 0x0019F0A0u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081e0c12;
L081e0bec:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x060134C8u;
    r0 = 0x08339318u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081e0bf8:
    r0 = r4;
    goto L081e0c0e;
L081e0bfc:
    r3 = 0x1420A864u;
    { int64_t _d = (int64_t)(r0) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000017u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 156)) = (uint8_t)r0;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 156)) = (uint8_t)r5;
    }
L081e0c0e:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e0c12:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e0c0e;
    return r0;
}
