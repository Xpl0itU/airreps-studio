/*
 * app_fn_082612E0 -- S865 stock function at 0x082612E0.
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
 * Joint steering drew 8 case(s) (8 passed) with assignments over glob0x1423eff0, ret0x8221b84, ret0x8259c3e, ret0x825c484, ret0x825c494, ret0x82612cc; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 120 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082612e0__082612e0.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259c3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825bdb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c494(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08260fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082612cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082612e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082612e0;
L082612e0:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082612cc(r0, r1, r2, r3);
    if (r0 == 0) goto L0826131e;
L082612e8:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826131e;
L082612f0:
    r0 = ext_08259c3e(r0, r1, r2, r3);
    if (r0 != 0) goto L08261316;
L082612f6:
    r0 = ext_0825c484(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0826132c;
L082612fe:
    r0 = ext_0825c494(r0, r1, r2, r3);
    if (r0 == 0) goto L0826131e;
L08261304:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000007u;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1015)) = (uint8_t)r4;
    r0 = ext_0825c6e8(r0, r1, r2, r3);
    goto L0826131e;
L08261316:
    r0 = ext_0825bdb8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082612f6;
L0826131e:
    r1 = 0x060BDAD4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08261322:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826132c:
    r3 = 0x1423EFECu;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r4 == 0) goto L08261338;
L08261332:
    r1 = 0x060BDB1Bu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08261322;
L08261338:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 512)) = (uint8_t)r4;
    r0 = ext_08260fb8(r0, r1, r2, r3);
    r1 = 0x060BDB71u;
    r2 = r4;
    goto L08261322;
    return r0;
}
