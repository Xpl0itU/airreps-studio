/*
 * app_fn_082122d0 -- S865 stock function at 0x082122D0.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HB);
 * 96 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 31/31 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 10 case(s); steering drew 7 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_082122d0__082122d0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082122d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082122d0;
L082122d0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L082122de;
L082122d6:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08212346;
L082122da:
    if ((fC && !fZ)) goto L082122e0;
L082122dc:
    if (r1 == 0) goto L082122fc;
L082122de:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082122e0:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082122de;
L082122e6:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08210b48(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821237e;
L082122f2:
    if ((fC && !fZ)) goto L08212372;
L082122f4:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082122de;
L082122f8:
    r1 = 0x00000020u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821230e;
L082122fc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000080u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08212330;
L08212302:
    if ((fC && !fZ)) goto L08212312;
L08212304:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821230c;
L08212308:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082122de;
L0821230c:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821230e:
    r0 = r4;
    goto L08212354;
L08212312:
    { int64_t _d = (int64_t)(r3) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000100u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082122de;
L08212318:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x08310E06u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310E06u;
    r2 = r0 & 0xFFFFu;
    r0 = r5;
    r0 = ext_08288c94(r0, r1, r2, r3);
    r1 = 0x00000200u;
    goto L0821230e;
L08212330:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x08310E06u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310E06u;
    r2 = r0 & 0xFFFFu;
    r0 = r5;
    r0 = ext_08288c94(r0, r1, r2, r3);
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821230e;
L08212346:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821236e;
L0821234c:
    if ((fC && !fZ)) goto L0821235c;
L0821234e:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082122de;
L08212352:
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08212354:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0821235c:
    { int64_t _d = (int64_t)(r3) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000400u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821236e;
L08212362:
    { int64_t _d = (int64_t)(r3) - (0x00000800u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000800u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821236e;
L08212368:
    { int64_t _d = (int64_t)(r3) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000200u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082122de;
L0821236e:
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821230e;
L08212372:
    { int64_t _d = (int64_t)(r3) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000200u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821237e;
L08212378:
    { int64_t _d = (int64_t)(r3) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000400u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082122de;
L0821237e:
    r1 = 0x00000100u;
    goto L0821230e;
    return r0;
}
