/*
 * app_fn_08279d94 -- S865 stock function at 0x08279D94.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GC run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 13/13 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08279d94__08279d94.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08279d20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082819a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08279d94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08279d94;
L08279d94:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    if (r1 == 0) goto L08279dd0;
L08279d9c:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279dd4;
L08279da0:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279df6;
L08279da4:
    if (r0 != 0) goto L08279dd0;
L08279da6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    r0 = ext_08279d20(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L08279dd0;
L08279db2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 1000)) = (uint8_t)r5;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    *(volatile uint16_t *)((_frame + 1002)) = (uint16_t)r2;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ext_082819a8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
L08279dc8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
L08279dca:
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08279dd0:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08279dd4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    r0 = ext_08279d20(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279dd0;
L08279de2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ext_082819a8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 1000)) = (uint8_t)r3;
    goto L08279dc8;
L08279df6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    r0 = ext_08279d20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279dd0;
L08279e02:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)((_frame + 1000)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    goto L08279dca;
    return r0;
}
