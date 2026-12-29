/*
 * app_fn_0823f004 -- S865 stock function at 0x0823F004.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 6 global fields); 146 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 17/17 (full).
 * Joint steering drew 7 case(s) under the extended search (depth 12, budget 48).
 * Steering drew 36 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823f004__0823f004.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2f3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dd64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ed18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823edd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ee6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ef48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a080(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823f004(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823f004;
L0823f004:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0830a080(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0823f016;
L0823f010:
    r0 = r4;
    r0 = ext_0823dd64(r0, r1, r2, r3);
L0823f016:
    r6 = 0x14239FCCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e2f3c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0823f060;
L0823f026:
    r3 = 0x1423A026u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r0 = ext_0823edd0(r0, r1, r2, r3);
    r0 = (r0 ^ 0x00000001u);
    r2 = r4;
    r5 = r0 & 0xFFu;
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r0 = ext_081e2f3c(r0, r1, r2, r3);
    r4 = r0;
L0823f042:
    r6 = 0x14239F8Cu;
    if (r4 != 0) goto L0823f048;
L0823f046:
    if (r5 == 0) goto L0823f064;
L0823f048:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    if (r4 == 0) goto L0823f05c;
L0823f04e:
    r1 = 0x0609FC8Bu;
    r0 = 0x08338F0Cu;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r5;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
L0823f05c:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823f060:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823f042;
L0823f064:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0609FCE0u;
    r0 = 0x08338F0Cu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = 0x14207798u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0823f05c;
L0823f07e:
    r0 = 0x0609FD19u;
    r4 = 0x1423A002u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r5;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d0f8c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L0823f098;
L0823f092:
    r0 = ext_0823ee6c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
L0823f098:
    r3 = 0x1423A026u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    if (r0 == 0) goto L0823f0b2;
L0823f09e:
    r0 = ext_0823ef48(r0, r1, r2, r3);
L0823f0a2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0823f0b2:
    r0 = ext_0823ed18(r0, r1, r2, r3);
    goto L0823f0a2;
    return r0;
}
