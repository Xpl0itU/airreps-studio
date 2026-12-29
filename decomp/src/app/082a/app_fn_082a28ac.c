/*
 * app_fn_082a28ac -- S865 stock function at 0x082A28AC.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task GU).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (2 pointer-arg accesses, 2 arg fields, 0 global fields); 40 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 26/26 (full).
 * Joint steering drew 10 case(s) under the extended search (depth 12, budget 48).
 * Steering drew 8 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082a28ac__082a28ac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082aeae2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a28ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a28ac;
L082a28ac:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r4 = r1;
    r3 = r2;
    if (r0 == 0) goto L082a28be;
L082a28b8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a28ba:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a28be:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r5 = r5 + r2;
    { int64_t _d = (int64_t)(r1) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000016u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -3));
    if (fZ) goto L082a28fe;
L082a28ca:
    if ((fC && !fZ)) goto L082a28e6;
L082a28cc:
    { int64_t _d = (int64_t)(r1) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a294e;
L082a28d0:
    { int64_t _d = (int64_t)(r1) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000014u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a28ba;
L082a28d4:
    r1 = r3 + 0x000001D4u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    if (r0 != 0) goto L082a2930;
L082a28e4:
    goto L082a2936;
L082a28e6:
    { int64_t _d = (int64_t)(r1) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000020u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a28ba;
L082a28ea:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 + 0x0000020Cu;
    r0 = ext_082d32bc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a28b8;
L082a28fa:
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a2910;
L082a28fe:
    r1 = r3 + 0x000001D4u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    if (r0 == 0) goto L082a2924;
L082a290e:
    r2 = 0x00000023u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a2910:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5;
    r0 = ext_082aeae2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000002u;
    }
    if (fZ) {
        r0 = 0x00000001u;
    }
    goto L082a28ba;
L082a2924:
    r0 = 0x00000015u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    if (r0 == 0) goto L082a2934;
L082a2930:
    r2 = 0x0000002Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a2910;
L082a2934:
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
L082a2936:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a2938:
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a2930;
L082a2942:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a2930;
L082a294c:
    goto L082a28b8;
L082a294e:
    r1 = r3 + 0x000001D4u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a290e;
L082a2960:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a2930;
L082a296c:
    r0 = 0x00000015u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fec(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a2930;
L082a2978:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a2938;
    return r0;
}
