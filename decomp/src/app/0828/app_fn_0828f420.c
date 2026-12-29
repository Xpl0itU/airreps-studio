/*
 * app_fn_0828f420 -- S865 stock function at 0x0828F420.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HM);
 * 111 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 19/19 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 8 case(s); steering drew 0 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_0828f420__0828f420.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a224(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ee68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f01c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f0e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f2d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f420(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828f420;
L0828f420:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r1;
    r7 = r2;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_0827a0c8(r0, r1, r2, r3);
    if (r0 == 0) goto L0828f478;
L0828f434:
    { int64_t _d = (int64_t)(r4) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000007u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828f43c;
L0828f438:
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f478;
L0828f43c:
    r0 = r5;
    r0 = ext_0828f2d0(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L0828f452;
L0828f446:
    r1 = 0x0603458Du;
    r0 = 0x0830F7D5u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0828f452:
    r1 = 0x06034536u;
    r0 = 0x0830F7D5u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r6 != 0) goto L0828f47c;
L0828f462:
    r1 = 0x060344D2u;
    r0 = 0x0830F7D5u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0828f470:
    r6 = 0x03FFFFF1u;
L0828f472:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828f478:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828f452;
L0828f47c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5;
    r0 = ext_0828f01c(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0828f496;
L0828f48a:
    r1 = 0x0603448Au;
    r0 = 0x0830F7D5u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L0828f470;
L0828f496:
    r1 = r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r2 = r7;
    r0 = r5;
    r0 = ext_0828ee68(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0828f4b4;
L0828f4a6:
    r2 = r0;
    r1 = 0x06034450u;
    r0 = 0x0830F7D5u;
    r6 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L0828f472;
L0828f4b4:
    r2 = *(volatile uint32_t *)((_frame + 996));
    r0 = r5;
    r0 = ext_0827a224(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f472;
L0828f4c2:
    r1 = r4;
    r0 = r5;
    r0 = ext_0828f0e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828f4d8;
L0828f4ce:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828f472;
L0828f4d4:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828f472;
L0828f4d8:
    r0 = r5 & 0xFFFFu;
    r3 = 0x0828F511u;
    r2 = 0x0BB8u;
    r1 = r5;
    r0 = (r0 | 0x3C000000u);
    r0 = ext_08282cb4(r0, r1, r2, r3);
    goto L0828f472;
    return r0;
}
