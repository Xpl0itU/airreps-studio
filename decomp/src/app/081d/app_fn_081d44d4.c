/*
 * app_fn_081d44d4 -- S865 stock function at 0x081D44D4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 20/20 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d44d4__081d44d4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d377c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d44d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d44d4;
L081d44d4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14209B0Au;
    r8 = 0x14206D68u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = r0;
    r6 = r1;
    if (r2 == 0) goto L081d44ea;
L081d44e6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    if (r3 != 0) goto L081d44fe;
L081d44ea:
    r1 = 0x06007B69u;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
L081d44fa:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d44fe:
    r0 = ext_081d377c(r0, r1, r2, r3);
    r3 = 0x14209B19u;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 10)));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if ((fN == fV)) goto L081d4516;
L081d450e:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 13)));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081d4540;
L081d4516:
    r1 = 0x06007BB3u;
    r0 = 0x08339318u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000005u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d4524:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d4530;
L081d452c:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d453a;
L081d4530:
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r5;
    r0 = ext_081d4440(r0, r1, r2, r3);
L081d453a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r5;
    goto L081d44fa;
L081d4540:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3)));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081d4558;
L081d4548:
    r3 = r0;
    r1 = 0x06007C01u;
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000003u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d4524;
L081d4558:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 5)));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081d4570;
L081d4560:
    r3 = r0;
    r1 = 0x06007C4Bu;
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000004u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d4524;
L081d4570:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081d4588;
L081d4578:
    r3 = r0;
    r1 = 0x06007C96u;
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d4524;
L081d4588:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 1)));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    r3 = r0;
    if ((fN != fV)) goto L081d45a2;
L081d4596:
    r1 = 0x06007CE1u;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d4524;
L081d45a2:
    r1 = 0x06007D2Cu;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d4524;
    return r0;
}
