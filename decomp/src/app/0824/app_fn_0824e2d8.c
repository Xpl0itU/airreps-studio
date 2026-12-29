/*
 * app_fn_0824e2d8 -- S865 stock function at 0x0824E2D8.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GU);
 * 113 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 8/8 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 1 case(s); steering drew 9 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fv/cand/sim/fn_0824e2d8__0824e2d8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e0dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824e2d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824e2d8;
L0824e2d8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r5 = 0x1423AF7Cu;
    r3 = r0;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    if (r4 != 0) goto L0824e32c;
L0824e2f2:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e2f8:
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_0824e0dc(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r3 = *(volatile uint32_t *)((_frame + 996));
    r1 = 0x060A90C4u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 984)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 976)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 968)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0824e32c:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e338;
L0824e330:
    if (r6 == 0) goto L0824e33c;
L0824e332:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
    goto L0824e2f8;
L0824e338:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e2f8;
L0824e33c:
    r4 = r6;
    goto L0824e2f8;
    return r0;
}
