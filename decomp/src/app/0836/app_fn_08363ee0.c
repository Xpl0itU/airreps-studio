/*
 * app_fn_08363ee0 -- S865 stock function at 0x08363EE0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08363ee0__08363ee0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083477a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08363d88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08363ee0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08363ee0;
L08363ee0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r0 = ext_08363d88(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08363f7e;
L08363eee:
    r3 = 0x04026C30u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08363f82;
L08363efa:
    r0 = ext_083477a4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    r0 = ext_08366398(r0, r1, r2, r3);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x0000009Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000009Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08366578(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 172)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 174)) = (uint8_t)r5;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x00000001u) | ((r5 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r2 = (r2 & ~0x00000001u) | ((r5 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x00000001u) | ((r5 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = 0x14245EB8u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 244)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 246)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 248)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 250)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 252)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 254)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 258)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint16_t)r3;
    r3 = 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 148)) = (uint16_t)r3;
L08363f7e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08363f82:
    r1 = 0x0833168Bu;
    r0 = 0x0832E881u;
    r2 = 0x028Bu;
    r0 = ext_08366848(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08363f7e;
    return r0;
}
