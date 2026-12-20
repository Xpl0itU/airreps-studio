/*
 * app_fn_083638dc -- S865 stock function at 0x083638DC.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_083638dc__083638dc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083638dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083638dc;
L083638dc:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416));
    r2 = (r2 | 0x00000040u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416));
    r2 &= ~0x00000040u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416));
    r2 = (r2 | 0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416));
    r2 &= ~0x00000010u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392));
    r2 = (r2 | 0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392));
    r2 &= ~0x00000002u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392));
    r2 = (r2 | 0x02000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = (r2 >> 0) & 0x001FFFFFu;
    r2 = 0x04E2u;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1360));
    r2 = (r2 >> 0) & 0x001FFFFFu;
    r1 = (r1 & ~0x001FFFFFu) | ((r2 << 0) & 0x001FFFFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1360)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1360));
    r1 = ~0x00000270u;
    r2 = (r2 >> 0) & 0x001FFFFFu;
    r2 = r2 + r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1364));
    r1 = (r1 & ~0x001FFFFFu) | ((r2 << 0) & 0x001FFFFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1364)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1416)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1368));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1368)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1392)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1342)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1343)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1396));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1396)) = (uint32_t)r2;
    return r0;
    return r0;
}
