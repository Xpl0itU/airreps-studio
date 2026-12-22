/*
 * app_fn_08346F10 -- S865 stock function at 0x08346F10.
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
 * Joint steering drew 2 case(s) (2 passed) with assignments over fld0:8, ptrarg0=NULL, ret0x83475ec; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 88 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08346f10__08346f10.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_083475ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083661f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346f10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08346f10;
L08346f10:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L08346f22;
L08346f16:
    r1 = 0x0832E917u;
    r0 = 0x0832E881u;
    r2 = 0x038Au;
    r0 = ext_08366848(r0, r1, r2, r3);
L08346f22:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r3 != 0) goto L08346f2a;
L08346f26:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08346f28:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08346f2a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_083475ec(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08346f46;
L08346f38:
    r1 = 0x0832E917u;
    r0 = 0x0832E881u;
    r2 = 0x0392u;
    r0 = ext_08366848(r0, r1, r2, r3);
    goto L08346f26;
L08346f46:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r0 = ext_083661f8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4)) + 4) = r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r1 = 0x04024B74u;
    }
    if ((!fC || fZ)) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 2)));
    }
    if ((!fC || fZ)) {
        r2 = r2 + 0x00000001u;
    }
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 2))) = (uint32_t)r2;
    }
    r0 = r4 + 0x00000018u;
    goto L08346f28;
    return r0;
}
