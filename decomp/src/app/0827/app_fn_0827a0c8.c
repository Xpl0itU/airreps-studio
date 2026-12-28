/*
 * app_fn_0827a0c8 -- S865 stock function at 0x0827A0C8.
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
 * Task KZ branch-join literal-provenance fix): 33 formed
 * cases completed on the original and compared identical
 * on the candidate, zero failures. Block
 * coverage 11/11 (full).
 * Joint steering drew 3 case(s); steering drew 1 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fv/cand/sim/fn_0827a0c8__0827a0c8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827a0c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827a0c8;
L0827a0c8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L0827a0e4;
L0827a0ce:
    r2 = 0x060D9BECu;
    r3 = 0x0183u;
    r1 = r2 + 0x0000004Au;
L0827a0d8:
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827a0dc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
L0827a0e0:
    if (r0 != 0) goto L0827a0f6;
L0827a0e2:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a0e4:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L0827a0dc;
L0827a0e8:
    r2 = 0x060D9C50u;
    r3 = 0x00000184u;
    r1 = r2 + 0x0000004Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827a0d8;
L0827a0f6:
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a0fe;
L0827a0fa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    goto L0827a0e0;
L0827a0fe:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827a0e2;
    return r0;
}
