/*
 * app_fn_082dc280 -- S865 stock function at 0x082DC280.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082dc280__082dc280.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dc280(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dc280;
L082dc280:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 144));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 146));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint16_t)r3;
    r3 = 0x14245C38u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r5 = r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 112));
    r2 = r2 + r3;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 150));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 151));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r3 = r3 + r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 112));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 23)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 163));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 244));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 66)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 246));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 173));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 174));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 175));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 178));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000114u;
    r0 = r5 + 0x00000046u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 180));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 34)) = (uint32_t)r3;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
