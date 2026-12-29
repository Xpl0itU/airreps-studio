/*
 * app_fn_0826f0c4 -- S865 stock function at 0x0826F0C4.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GU);
 * 95 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 20/20 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 12 case(s); steering drew 28 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_0826f0c4__0826f0c4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826eb48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826eba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282f24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826f0c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826f0c4;
L0826f0c4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x20050000u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 57));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r1;
    r7 = r2;
    if (fZ) goto L0826f1e6;
L0826f0dc:
    r3 = r3 + 0x00040000u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826f256;
L0826f0e6:
    r3 = r3 - 0x00050000u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    if (!fZ) goto L0826f16c;
L0826f0f2:
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r1 + 0x00000002u;
    *(volatile uint16_t *)((_frame + 962)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r0;
    if ((fC && !fZ)) goto L0826f172;
L0826f106:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Au;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L0826f120:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Eu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint16_t *)((_frame + 962));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r7;
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r0;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    if (!fZ) goto L0826f1a8;
L0826f13e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 81)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 966));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 85)) = (uint16_t)r2;
    r2 = 0x0826E915u;
    r1 = *(volatile uint16_t *)((_frame + 964));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = 0x20040000u;
    *(volatile uint16_t *)((_frame + 969)) = (uint16_t)r1;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 83)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r3;
    r0 = ext_0826e720(r0, r1, r2, r3);
L0826f16c:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826f172:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r1 ? (r6 / r1) : 0;
    r6 = r6 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 * r1 + r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Au;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 * r1 + r8;
    r1 = r1 + r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = r6 * r1 + r8;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0826f120;
L0826f1a8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    r1 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826f1e0;
L0826f1b2:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 971)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r3 = 0x00000028u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 969)) = (uint16_t)r2;
    *(volatile uint8_t *)((_frame + 974)) = (uint8_t)r3;
    r0 = ext_0826eb48(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r1 = 0x00000081u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826f1d8:
    r0 = 0x20040000u;
L0826f1da:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0826f16c;
L0826f1e0:
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826f1d8;
L0826f1e6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 ? (r3 / r1) : 0;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 * r3 + r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000000u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Eu;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r8;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 85));
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 966));
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r7;
    r1 = r2 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r4;
    if ((fN == fV)) goto L0826f250;
L0826f226:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Du;
    r1 = r5 + 0x00000041u;
    *(volatile uint16_t *)((_frame + 979)) = (uint16_t)r2;
    *(volatile uint16_t *)((_frame + 977)) = (uint16_t)r3;
    r0 = ext_08282f24(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0826eba0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r1 = 0x00000081u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826f24c:
    r0 = r6;
    goto L0826f1da;
L0826f250:
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
L0826f252:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826f24c;
L0826f256:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r2;
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    goto L0826f252;
    return r0;
}
