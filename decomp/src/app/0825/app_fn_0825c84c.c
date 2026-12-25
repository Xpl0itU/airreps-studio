/*
 * app_fn_0825c84c -- S865 stock function at 0x0825C84C.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 117 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Joint steering drew 14 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0825c84c__0825c84c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e47c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c4bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c820(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e4e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082612e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082613a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825c84c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825c84c;
L0825c84c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423B2E8u;
    r1 = 0x060B847Du;
    r3 = r0;
    r5 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r1 = (r2 >> 1) & 0x00000001u;
    r0 = (r2 & 0x00000001u);
    r0 = ext_0825c4bc(r0, r1, r2, r3);
    r2 = (r2 & ~0x00000001u) | ((r5 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r2;
    r6 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825e4e8(r0, r1, r2, r3);
    r0 = ext_082536ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000006u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c8a4;
L0825c884:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c904;
L0825c88c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r1 = (r0 >> 1) & 0x00000001u;
    r0 = (r0 & 0x00000001u);
    r0 = ext_0825c4bc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c8e0;
L0825c8a0:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c8e4;
L0825c8a4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = (r0 >> 1) & 0x00000001u;
    r0 = (r0 & 0x00000001u);
    r0 = ext_0825c4bc(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_0820e47c(r0, r1, r2, r3);
    r1 = 0x060B84BDu;
    r3 = r0;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c916;
L0825c8cc:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825c91a;
L0825c8d0:
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825c8d8;
L0825c8d4:
    { int64_t _d = (int64_t)(r4) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000080u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c916;
L0825c8d8:
    r0 = ext_082612e0(r0, r1, r2, r3);
L0825c8dc:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825c8e0:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c8a4;
L0825c8e4:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 38)) = (uint8_t)r5;
    r0 = r5;
    r0 = ext_0825c558(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r3 = 0x000000C8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = ext_0825c530(r0, r1, r2, r3);
    r0 = 0x0000003Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c820(r0, r1, r2, r3);
    goto L0825c8a4;
L0825c904:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000007u;
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r5;
    r0 = ext_0825c6e8(r0, r1, r2, r3);
    goto L0825c8a4;
L0825c916:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825c8dc;
L0825c91a:
    r0 = ext_082613a8(r0, r1, r2, r3);
    goto L0825c8dc;
    return r0;
}
