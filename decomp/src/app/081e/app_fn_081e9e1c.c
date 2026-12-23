/*
 * app_fn_081e9e1c -- S865 stock function at 0x081E9E1C.
 *
 * C conversion (Task GI, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GI run, 2026-12-23): this record entered Task GI as a
 * coverage-partial PASS of the GC/GE/GH formed runs.
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 140 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 19/19 (full).
 * Joint steering drew 10 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e9e1c__081e9e1c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e98dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e9a28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e9d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082948b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294934(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e9e1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e9e1c;
L081e9e1c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r3 = r0;
    r0 = 0x08338F28u;
    r5 = r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0601DDD0u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e9e60;
L081e9e36:
    switch (r4) {
    case 0: goto L081e9e3e;
    case 1: goto L081e9e66;
    case 2: goto L081e9e76;
    case 3: goto L081e9eb6;
    default: return r0; }
L081e9e3e:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142304A0u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x142304B4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    if (r3 != 0) goto L081e9e60;
L081e9e4e:
    r0 = ext_081e98dc(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r0;
    if (r0 != 0) goto L081e9e60;
L081e9e56:
    r2 = r0;
    r1 = 0x0601DE0Bu;
    r0 = 0x08338F28u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081e9e60:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e9e66:
    r0 = ext_081e9a28(r0, r1, r2, r3);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142304A0u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    goto L081e9e60;
L081e9e76:
    r4 = 0x142304A0u;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 != 0) goto L081e9eaa;
L081e9e80:
    r0 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = ext_081e9d60(r0, r1, r2, r3);
    if (r0 != 0) goto L081e9ea6;
L081e9e88:
    r2 = (uint32_t)(uintptr_t)(_frame + 992);
L081e9e8a:
    r1 = r5;
    r0 = r4 + 0x0000000Cu;
    r0 = ext_082948b8(r0, r1, r2, r3);
    if (r0 != 0) goto L081e9ea0;
L081e9e96:
    r0 = 0x142304A0u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
L081e9ea0:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L081e9e60;
L081e9ea6:
    r2 = 0x0830ED60u;
    goto L081e9e8a;
L081e9eaa:
    r1 = 0x0601DE5Cu;
    r0 = 0x08338F28u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081e9ea0;
L081e9eb6:
    r4 = 0x142304A0u;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e9ea0;
L081e9ecc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e9ea0;
L081e9ed2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e9ea0;
L081e9ed8:
    r1 = 0x0601DEAAu;
    r0 = 0x08338F28u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_08294934(r0, r1, r2, r3);
    goto L081e9ea0;
    return r0;
}
