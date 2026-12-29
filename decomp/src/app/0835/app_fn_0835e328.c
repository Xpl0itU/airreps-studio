/*
 * app_fn_0835e328 -- S865 stock function at 0x0835E328.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GU);
 * 136 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 11/11 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 6 case(s); steering drew 27 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_0835e328__0835e328.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08346da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08349100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834af24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834c0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834d6ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834fb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e26c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e2e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083659dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835e328(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835e328;
L0835e328:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x0402445Cu;
    r3 = 0xB0010000u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108)) = (uint32_t)r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r3 = 0x14245EE0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = ext_0834d6ec(r0, r1, r2, r3);
    r0 = ext_0834a300(r0, r1, r2, r3);
    r0 = ext_08349100(r0, r1, r2, r3);
    r0 = ext_0834af24(r0, r1, r2, r3);
    r0 = ext_0834fb00(r0, r1, r2, r3);
    r0 = ext_0834c0c8(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108)) = (uint32_t)r0;
    r3 = r4;
    if (r2 == 0) goto L0835e396;
L0835e35e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 85));
    if (r2 == 0) goto L0835e396;
L0835e364:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint8_t)r5;
    r0 = ext_08346828(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 88)) + 4);
    r0 = ext_08346da8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835e38a;
L0835e37e:
    r1 = 0x083311F2u;
    r0 = 0x0832E881u;
    r2 = 0x07E1u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835e38a:
    r0 = ext_083659dc(r0, r1, r2, r3);
L0835e38e:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0835e396:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 85));
    if (r2 == 0) goto L0835e3ba;
L0835e39c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 85)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835e3b4;
L0835e3a8:
    r1 = 0x083311F2u;
    r0 = 0x0832E881u;
    r2 = 0x07EEu;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835e3b4:
    r0 = ext_0835e26c(r0, r1, r2, r3);
    goto L0835e38e;
L0835e3ba:
    r0 = ext_0835e2e8(r0, r1, r2, r3);
    goto L0835e38e;
    return r0;
}
