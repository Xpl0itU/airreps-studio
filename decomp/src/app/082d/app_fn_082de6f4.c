/*
 * app_fn_082de6f4 -- S865 stock function at 0x082DE6F4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082de6f4__082de6f4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3e08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082de6f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082de6f4;
L082de6f4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = 0x04025B98u;
    r6 = r6 + r0;
    r7 = 0x000001B4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -2));
    r7 = r3 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r7 + 0x00000578u;
    r7 = r7 + r4;
    r10 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1412));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08308dc0(r0, r1, r2, r3);
    r9 = r0;
    r0 = ext_08309ba0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1404));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1412));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r3 = (r3 >> 4) & 0x00000001u;
    r2 = (r2 & ~0x00000001u) | ((r3 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r2 = (r2 >> 5) & 0x00000001u;
    r3 = (r3 & ~0x00000010u) | ((r2 << 4) & 0x00000010u);
    r3 = (r3 & ~0x00000020u) | ((r2 << 5) & 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r1 = (r3 >> 0) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r1;
    r2 = (r3 & 0x0000000Fu);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r1 = (r3 >> 0) & 0x0000000Fu;
    r3 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000003u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 26)) = (uint8_t)r3;
    r3 = r2 - 0x0000000Cu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000003u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 27)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r3;
    r11 = r11 + r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint8_t)r3;
    r0 = r11;
    r0 = ext_08309a90(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1412));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1552)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x0000001Eu;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1422)) = (uint16_t)r3;
    }
    if (fZ) {
        r3 = 0x00000014u;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1426)) = (uint16_t)r3;
    }
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint32_t)r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 22)) = (uint8_t)r1;
    r8 = r4;
    r2 = r9;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_08309e80(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27));
    r2 = r2 + r1;
    r3 = r3 + r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r2;
    r3 = r3 + 0x000001E0u;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 59)) = (uint8_t)r3;
    r3 = 0x1012u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r3)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x1092u;
    }
    r2 = 0x100Eu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r3)) = (uint8_t)r7;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57)) = (uint8_t)r7;
    }
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r2));
    if (!fZ) goto L082de872;
L082de832:
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x060D0672u;
    r3 = r9;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082de844:
    r1 = r4;
    r0 = r9;
    r0 = ext_082c3e08(r0, r1, r2, r3);
    r2 = 0x100Eu;
    r0 = r10;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r2));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r2)) = (uint8_t)r3;
    r0 = ext_08309200(r0, r1, r2, r3);
    r0 = 0x142453B4u;
    r2 = 0x00000050u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082de872:
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x060D06C2u;
    r3 = r9;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082de844;
    return r0;
}
