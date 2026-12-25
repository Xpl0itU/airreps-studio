/*
 * app_fn_082d5dd0 -- S865 stock function at 0x082D5DD0.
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
 * cwork/fp-band1/sim/fn_082d5dd0__082d5dd0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308be0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083092f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d5dd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d5dd0;
L082d5dd0:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0402445Cu;
    r2 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x000001B4u;
    r3 = r1 * r3 + r2;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r0 = ext_083093a0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = 0xB0010000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    if (r3 != 0) goto L082d5e02;
L082d5dfa:
    r2 = 0x14245CF6u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint16_t)r3;
L082d5e02:
    r0 = ext_08309d50(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = r8 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_0830a030(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r7 = (r3 >> 4) & 0x00000001u;
    r6 = (r3 >> 5) & 0x00000001u;
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 &= ~0x00000020u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    if (r3 == 0) goto L082d5e48;
L082d5e3e:
    r1 = 0x08330FFBu;
    r0 = 0x0832E881u;
    r2 = 0x0000006Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d5e48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    r8 = 0x14245CB0u;
    if (r3 != 0) goto L082d5eac;
L082d5e52:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r3 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d5e66;
L082d5e60:
    r0 = r4;
    r0 = ext_082d5d30(r0, r1, r2, r3);
L082d5e66:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 276));
    r0 = ext_0830a230(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0xEB61u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r0 = ext_08308f90(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r0;
    r0 = ext_08308f90(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x082D5F31u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r0 = (r0 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r0;
L082d5e9a:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 37)) = (uint8_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r4;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d5eac:
    r0 = ext_083098f0(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x000000E3u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r9 = r0;
    r0 = ext_08308f90(r0, r1, r2, r3);
    r3 = 0x082D5F91u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r0 = ext_083092f0(r0, r1, r2, r3);
    goto L082d5e9a;
    return r0;
}
