/*
 * app_fn_0825e3fc -- S865 stock function at 0x0825E3FC.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 119 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 26/26 (full).
 * Joint steering drew 7 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0825e3fc__0825e3fc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259c3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c494(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c4d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825ca10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e0ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825e3fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825e3fc;
L0825e3fc:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1423B38Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0825c484(r0, r1, r2, r3);
    if (r0 != 0) goto L0825e422;
L0825e40e:
    r0 = ext_0825c494(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825e422;
L0825e416:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x060B9A98u;
    r0 = 0x08339008u;
    return r0;
L0825e422:
    r0 = ext_0825c484(r0, r1, r2, r3);
    if (r0 != 0) goto L0825e446;
L0825e428:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000001u;
    }
    if (!fZ) {
        r4 = 0x00000003u;
    }
    r0 = ext_0825ca10(r0, r1, r2, r3);
    if (r0 == 0) goto L0825e480;
L0825e436:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0825e446:
    r0 = ext_0825c494(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825e428;
L0825e44e:
    r0 = ext_08259c3e(r0, r1, r2, r3);
    if (r0 != 0) goto L0825e460;
L0825e454:
    r0 = ext_0825ca10(r0, r1, r2, r3);
    if (r0 == 0) goto L0825e4a6;
L0825e45a:
    r0 = ext_0825c4d4(r0, r1, r2, r3);
    r5 = r0;
L0825e460:
    r7 = 0x08317FB0u;
    r1 = (r5 >> 3) & 0x00000001u;
    r0 = (r5 >> 2) & 0x00000001u;
    r6 = (r5 >> 1) & 0x00000001u;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r5 & 0x00000001u);
L0825e474:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825e4aa;
L0825e47c:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825e480:
    r0 = ext_081fe100(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825e436;
L0825e48a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r4;
    r0 = ext_0825e0ec(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0825e1dc(r0, r1, r2, r3);
    r0 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0825e4a6:
    r5 = 0x00000006u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825e460;
L0825e4aa:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825e4ca;
L0825e4b2:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r4));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825e474;
L0825e4ba:
    switch (r2) {
    case 0: goto L0825e4cc;
    case 1: goto L0825e4c2;
    case 2: goto L0825e4d4;
    case 3: goto L0825e4d0;
    default: return r0; }
L0825e4c2:
    r2 = r6;
L0825e4c4:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825e474;
L0825e4c8:
    goto L0825e436;
L0825e4ca:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825e4cc:
    r2 = r5;
    goto L0825e4c4;
L0825e4d0:
    r2 = r1;
    goto L0825e4c4;
L0825e4d4:
    r2 = r0;
    goto L0825e4c4;
    return r0;
}
