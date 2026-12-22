/*
 * app_fn_081E65D4 -- S865 stock function at 0x081E65D4.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x81e6234; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 36 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081e65d4__081e65d4.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e65d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e65d4;
L081e65d4:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = *(volatile uint32_t *)((_frame + 1024));
    r7 = r1;
    r5 = r2;
    r8 = r3;
    r11 = r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r10 = r0 + 0x00000001u;
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = r9 + 0x00000018u;
    r0 = r0 + r10;
    r0 = r0 + r6;
    r0 = ext_081e6234(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081e6612;
L081e6604:
    r1 = r0;
    r0 = 0x0601CDF5u;
    r0 = ext_081e5f68(r0, r1, r2, r3);
L081e660c:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e6612:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 1028));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint8_t)r5;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r3;
    r5 = r0 + 0x00000018u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17)) = (uint8_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18)) = (uint16_t)r9;
    r2 = r10;
    r1 = r11;
    r0 = r5;
    r5 = r5 + r10;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    r0 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r9;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r5) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L081e660c;
    return r0;
}
