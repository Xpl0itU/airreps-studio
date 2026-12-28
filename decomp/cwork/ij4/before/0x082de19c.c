/*
 * app_fn_082de19c -- S865 stock function at 0x082DE19C.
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
 * cwork/fp-band1/sim/fn_082de19c__082de19c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308bd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082de19c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082de19c;
L082de19c:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082de22c;
L082de1a8:
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r5 + r0;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309180(r0, r1, r2, r3);
    r2 = 0xB0010188u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r2 = 0xB0010190u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 236)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 225)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_08308bd0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 254)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 250)) = (uint16_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 240)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 240)) + 4) = r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 252)) = (uint16_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint8_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 50)) = (uint16_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint16_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint8_t)r7;
L082de22c:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
