/*
 * app_fn_0828d02c -- S865 stock function at 0x0828D02C.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task HB).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (7 pointer-arg accesses, 2 arg fields, 0 global fields); 96 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Steering drew 14 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0828d02c__0828d02c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828cc18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d28c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d2e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828d02c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828d02c;
L0828d02c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r6 = r0 - 0x0000001Cu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0602E5C6u;
    r0 = 0x0832DCA7u;
    r3 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828d080;
L0828d04a:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828d0b0;
L0828d04e:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828d0aa;
L0828d052:
    r0 = r6;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = ext_0828d28c(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    r2 = (r0 & ~0x00000008u);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L0828d0a4;
L0828d06c:
    r4 = 0x03FFFFF2u;
L0828d06e:
    r1 = 0x0602E578u;
    r0 = 0x0832DCA7u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828d07a:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828d080:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r2;
    r0 = r6;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1004));
    r1 = r0;
    r0 = r6;
    r0 = ext_0828d2e0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    r2 = (r0 & ~0x00000008u);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0828d06c;
L0828d0a0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
L0828d0a4:
    r2 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828d06e;
L0828d0aa:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r4;
    goto L0828d07a;
L0828d0b0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828d0aa;
L0828d0b6:
    r1 = 0x08310EF9u;
    r0 = r6;
    r0 = ext_0828cc18(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828d0a4;
L0828d0c4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r0;
    goto L0828d0a4;
    return r0;
}
