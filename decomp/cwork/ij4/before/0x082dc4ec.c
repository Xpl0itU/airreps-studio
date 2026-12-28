/*
 * app_fn_082dc4ec -- S865 stock function at 0x082DC4EC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082dc4ec__082dc4ec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dc4ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dc4ec;
L082dc4ec:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 228));
    r5 = r0;
    r4 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc5c8;
L082dc4fc:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CE980u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 232));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 229));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 54)) = (uint16_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint16_t)r3;
L082dc536:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 236));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc5ce;
L082dc53e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 240));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 59)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 61)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 62)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 63)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint16_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r1 = 0x060CE9C0u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082dc58e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 221));
    if (r3 == 0) goto L082dc5d4;
L082dc594:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CEA10u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 224));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 222));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint16_t)r3;
L082dc5c4:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dc5c8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 44)) = (uint8_t)r3;
    goto L082dc536;
L082dc5ce:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58)) = (uint8_t)r3;
    goto L082dc58e;
L082dc5d4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r3;
    goto L082dc5c4;
    return r0;
}
