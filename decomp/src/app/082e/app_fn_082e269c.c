/*
 * app_fn_082e269c -- S865 stock function at 0x082E269C.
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
 * cwork/fp-band1/sim/fn_082e269c__082e269c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e269c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e269c;
L082e269c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x04026C30u;
    r0 = r0 + r3;
    r1 = 0x00000170u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    r3 = r1 * r3 + r2;
    r3 = r3 + 0x000015E0u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = (r3 & 0x0000000Fu);
    r1 = (r1 & ~0x000000F0u) | ((r3 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r1 = (r1 & 0x00000003u);
    r4 = (r4 & ~0x000000C0u) | ((r1 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r4;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r4 = (r4 & 0x00000003u);
    r5 = (r5 & ~0x00000030u) | ((r4 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r5;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    r5 = (r5 & 0x0000000Fu);
    r6 = (r6 & ~0x000000F0u) | ((r5 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r6;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r6 = (r6 & 0x00000003u);
    r7 = (r7 & ~0x0000000Cu) | ((r6 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r7 = r7 & 0xFFu;
    r0 = (r0 & 0x00000003u);
    r7 = (r7 & ~0x00000030u) | ((r0 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r7;
    *(volatile uint32_t *)((_frame + 988)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 980)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r5;
    r1 = 0x060D1A73u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
