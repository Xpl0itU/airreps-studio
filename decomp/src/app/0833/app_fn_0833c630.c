/*
 * app_fn_0833c630 -- S865 stock function at 0x0833C630.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HB);
 * 82 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 14/14 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 6 case(s); steering drew 48 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fv/cand/sim/fn_0833c630__0833c630.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f2ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833c630(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833c630;
L0833c630:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L0833c644;
L0833c636:
    r1 = 0x060144E6u;
    r2 = 0x053Eu;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833c644:
    r3 = 0x1420B108u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833c68e;
L0833c64c:
    r0 = ext_0833f2ac(r0, r1, r2, r3);
    r3 = 0x1420B10Cu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x1420B110u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_0833f324(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833c692;
L0833c662:
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833c692;
L0833c666:
    r3 = 0x1420B2B0u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833c67e;
L0833c66c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    if (r3 != 0) goto L0833c692;
L0833c670:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000002u;
    }
    if (!fZ) {
        r0 = 0x00000003u;
    }
L0833c67c:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833c67e:
    r3 = 0x1420B2C4u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833c696;
L0833c684:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000004u;
    }
    if (!fZ) {
        r0 = 0x00000001u;
    }
    goto L0833c67c;
L0833c68e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833c67c;
L0833c692:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833c67c;
L0833c696:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833c67c;
    return r0;
}
