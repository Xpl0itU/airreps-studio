/*
 * app_fn_082dc3be -- S865 stock function at 0x082DC3BE.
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
 * cwork/fp-band1/sim/fn_082dc3be__082dc3be.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dc3be(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dc3be;
L082dc3be:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 144)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 146)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 56)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 128)) = (uint32_t)r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 142)) = (uint16_t)r2;
    r5 = r1;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 136)) = (uint16_t)r2;
    r1 = r2 & 0xFFFFu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 138)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 140)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 150)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 151)) = (uint8_t)r2;
    r3 = r1 * r3 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 156)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 160)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 96)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 163)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 66));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 244)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 68));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 246)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 172)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 173)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 30));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 174)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 175)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 176)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 178)) = (uint8_t)r3;
    r4 = r0;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000046u;
    r0 = r0 + 0x00000114u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 34));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 180)) = (uint32_t)r3;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
