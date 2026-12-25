/*
 * app_fn_082166b8 -- S865 stock function at 0x082166B8.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (2 pointer-arg accesses, 1 arg fields, 0 global fields); 80 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Joint steering drew 1 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): callee-return object field steering (E-PROV callret).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_082166b8__082166b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082191d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082166b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082166b8;
L082166b8:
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
    r6 = r1;
    r4 = r0;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r7 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r4 != 0) goto L082166dc;
L082166d0:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821670e;
L082166d6:
    { uint64_t _s = (uint64_t)(r8) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r8) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (fZ) goto L0821670e;
L082166dc:
    r1 = (r7 & 0x000000BFu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216706;
L082166e2:
    r2 = r6;
    r0 = r4;
    r0 = ext_082191d8(r0, r1, r2, r3);
    r5 = r0;
L082166ec:
    *(volatile uint32_t *)((_frame + 988)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x06079738u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r7;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08216706:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082166ec;
L0821670e:
    r5 = 0x03FFFFF1u;
    goto L082166ec;
    return r0;
}
