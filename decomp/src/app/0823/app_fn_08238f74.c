/*
 * app_fn_08238f74 -- S865 stock function at 0x08238F74.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08238f74__08238f74.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7a14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d8328(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08238f74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08238f74;
L08238f74:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r6 = r0;
    r4 = r1;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238ffe;
L08238f80:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1)) + 4) = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_081d7a14(r0, r1, r2, r3);
    r1 = r4 + 0x00000104u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d8328(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = 0x00040200u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) + 4) = r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 208)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 88)) + 4) = r5;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0xBB80u;
    r6 = 0x00000300u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 96)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 112)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 328)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 440)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 440)) + 4) = r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 213)) = (uint8_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 452)) = (uint32_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 120)) = (uint8_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 472)) = (uint32_t)r3;
L08238ffe:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
