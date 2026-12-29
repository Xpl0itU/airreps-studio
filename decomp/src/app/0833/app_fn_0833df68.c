/*
 * app_fn_0833df68 -- S865 stock function at 0x0833DF68.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HB);
 * 75 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 19/19 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 6 case(s); steering drew 49 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_0833df68__0833df68.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ccb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833df68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833df68;
L0833df68:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r0;
    if (r0 != 0) goto L0833df7e;
L0833df70:
    r1 = 0x06015A69u;
    r2 = 0x043Du;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833df7e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    if (r3 == 0) goto L0833df90;
L0833df82:
    r1 = 0x06015AABu;
    r2 = 0x0441u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833df90:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L0833dfa6;
L0833df94:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r3 == 0) goto L0833dfa6;
L0833df98:
    r1 = 0x06015AFEu;
    r2 = 0x0446u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833dfa6:
    r0 = ext_0833f52c(r0, r1, r2, r3);
    r7 = 0; /* mrs basepri: modelled 0 */
    r3 = 0x00000010u;
    /* msr basepri, r3 (modelled no-op) */
    /* isb (no observable effect in model) */
    /* dsb (no observable effect in model) */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0833e012;
L0833dfc6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 69));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (uint32_t)((int32_t)(r2 << 24) >> 24);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    if (!fZ) goto L0833dff6;
L0833dfd4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    if (r3 != 0) goto L0833dfdc;
L0833dfd8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833dff0;
L0833dfdc:
    r0 = r4 + 0x00000024u;
    r0 = ext_0833ccb4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833dfd8;
L0833dfe8:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833dfd8;
L0833dfec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
L0833dff0:
    /* msr basepri, r7 (modelled no-op) */
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833dff6:
    { int64_t _d = (int64_t)(r5) - (0x0000007Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000007Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833e008;
L0833dffa:
    r1 = 0x06015B9Fu;
    r2 = 0x04ACu;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833e008:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (uint32_t)((int32_t)(r5 << 24) >> 24);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 69)) = (uint8_t)r5;
    goto L0833dfd8;
L0833e012:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833dff0;
    return r0;
}
