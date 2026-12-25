/*
 * app_fn_082e0b20 -- S865 stock function at 0x082E0B20.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, 2026-12-25): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e0b20__082e0b20.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308d00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ef0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a3d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e0b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e0b20;
L082e0b20:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = 0x04025B98u;
    r3 = r3 + r0;
    r6 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r2 = 0x000001B4u;
    r2 = r2 * r0 + r7;
    r1 = (r1 >> 4) & 0x00000001u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r5 = (r5 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r5;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r5 = (r5 >> 5) & 0x00000001u;
    r1 = (r1 & ~0x00000010u) | ((r5 << 4) & 0x00000010u);
    r1 = (r1 & ~0x00000020u) | ((r5 << 5) & 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 18)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    r5 = (r1 >> 0) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r5;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r12 = (r5 >> 0) & 0x0000000Fu;
    r5 = (r5 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r5) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Cu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = (r1 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r1) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r5 = 0x00000003u;
    }
    if ((fC && !fZ)) {
        r5 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r1 = 0x00000003u;
    }
    if ((fC && !fZ)) {
        r1 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 26)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 27)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r1;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r1;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 26));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 27));
    r2 = r2 + r12;
    r1 = r1 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r5;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r5;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e0c08;
L082e0bc0:
    r2 = 0xB0010000u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1388));
    r1 = (r1 & ~0x000003FFu) | ((r0 << 0) & 0x000003FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1388)) = (uint32_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1412));
    r3 = (r3 & ~0x000003FFu) | ((r1 << 0) & 0x000003FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1412)) = (uint32_t)r3;
    r3 = 0x142423F5u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_08309600(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_08309bc0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0830a3d0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08308d00(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309ef0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08308e40(r0, r1, r2, r3);
L082e0c08:
    r0 = r6;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
