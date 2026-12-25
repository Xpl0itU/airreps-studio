/*
 * app_fn_0828b590 -- S865 stock function at 0x0828B590.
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
 * instruction stream (2 pointer-arg accesses, 2 arg fields, 0 global fields); 83 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Joint steering drew 4 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_0828b590__0828b590.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08289248(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bd3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828b590(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828b590;
L0828b590:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 88));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if ((fC && !fZ)) goto L0828b5ec;
L0828b5a0:
    r1 = r0 + 0x00000046u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 82));
    r0 = ext_0828bd3c(r0, r1, r2, r3);
    r1 = 0x06030046u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r6 = r0;
    r3 = r5;
    r0 = 0x0832D44Fu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 == 0) goto L0828b5ec;
L0828b5be:
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = r5;
    r0 = ext_08289248(r0, r1, r2, r3);
    r1 = 0x0832DA11u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r6;
    r4 = r0;
    r3 = r0;
    r2 = r5;
    r0 = 0x0832D44Cu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    if (r4 == 0) goto L0828b5e8;
L0828b5da:
    r2 = r4 & 0xFFFFu;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = r5;
    r0 = ext_08288c94(r0, r1, r2, r3);
L0828b5e4:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828b5e8:
    r0 = r4;
    goto L0828b5e4;
L0828b5ec:
    r0 = 0x03FFFFF1u;
    goto L0828b5e4;
    return r0;
}
