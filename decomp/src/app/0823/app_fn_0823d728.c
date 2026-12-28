/*
 * app_fn_0823d728 -- S865 stock function at 0x0823D728.
 *
 * C conversion (Task KZ, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task KZ run, 2026-12-28): reach sample of the Task KZ derive-fix census: this record's standing derivation was poisoned by the gen_band.derive literal-provenance bug (440 of 643 diag-carrying derivations differed pre/post fix); re-run on the fixed chain converts.
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): 47 formed
 * cases completed on the original and compared identical
 * on the candidate, zero failures. Block
 * coverage 11/11 (full).
 * Joint steering drew 3 case(s); steering drew 9 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fv/cand/sim/fn_0823d728__0823d728.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823d714(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823d728(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823d728;
L0823d728:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r5 = r2;
    r4 = r0;
    if (r0 != 0) goto L0823d762;
L0823d732:
    r3 = 0x14239F5Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r3 = (r0 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d752;
L0823d740:
    r0 = (r0 & 0x0000000Fu);
    { uint64_t _s = (uint64_t)(r0) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0823d746:
    r0 = ext_0823d714(r0, r1, r2, r3);
L0823d74a:
    r3 = 0x14239F5Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 2))) = (uint32_t)r4;
    goto L0823d766;
L0823d752:
    { int64_t _d = (int64_t)(r0) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000030u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d75a;
L0823d756:
    r0 = 0x00000060u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823d746;
L0823d75a:
    { int64_t _d = (int64_t)(r0) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000031u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d74a;
L0823d75e:
    r0 = 0x00000061u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823d746;
L0823d762:
    { int64_t _d = (int64_t)(r0) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000038u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d74a;
L0823d766:
    r1 = r6;
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_0823d714(r0, r1, r2, r3);
    return r0;
}
