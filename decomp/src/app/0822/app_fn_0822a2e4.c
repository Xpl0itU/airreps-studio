/*
 * app_fn_0822a2e4 -- S865 stock function at 0x0822A2E4.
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
 * Task KZ branch-join literal-provenance fix): 107 formed
 * cases completed on the original and compared identical
 * on the candidate, zero failures. Block
 * coverage 12/12 (full).
 * Joint steering drew 4 case(s); steering drew 0 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fv/cand/sim/fn_0822a2e4__0822a2e4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822a2e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822a2e4;
L0822a2e4:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (r0 != 0) goto L0822a2fa;
L0822a2e8:
    if (r1 != 0) goto L0822a2f0;
L0822a2ea:
    r3 = 0x142352F8u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
L0822a2ee:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822a2f0:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822a310;
L0822a2f4:
    r3 = 0x142352F8u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    goto L0822a2ee;
L0822a2fa:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822a310;
L0822a2fe:
    if (r1 != 0) goto L0822a306;
L0822a300:
    r3 = 0x142352F8u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    goto L0822a2ee;
L0822a306:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822a310;
L0822a30a:
    r3 = 0x142352F8u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7));
    goto L0822a2ee;
L0822a310:
    r0 = 0x08338908u;
    r1 = 0x060907EFu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822a2ee;
    return r0;
}
