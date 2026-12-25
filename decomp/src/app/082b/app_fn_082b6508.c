/*
 * app_fn_082b6508 -- S865 stock function at 0x082B6508.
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
 * cwork/fp-band1/sim/fn_082b6508__082b6508.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b6508(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b6508;
L082b6508:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r0 = r1;
    r4 = r2;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 88));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r3 = r6;
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf634(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x0000001Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r6) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 35));
    r0 = (r3 & 0x0000000Fu);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r3 = (r3 & ~0x0000000Fu);
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r0 = (r3 & 0x0000000Fu);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r3 = (r3 & ~0x0000000Fu);
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 46));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r3 = (r3 & ~0x00000080u) | ((r0 << 7) & 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 72));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 9)) = (uint16_t)r3;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 74));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 11));
    r3 = (r3 & ~0x0000000Fu) | ((r0 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 76));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint16_t)r3;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 78));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    r3 = (r3 & ~0x0000000Fu) | ((r0 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 15)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 17)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 19)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint16_t)r3;
    }
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 22)) = (uint8_t)r3;
    }
    r2 = 0x00000000u;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint8_t)r2;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 21)) = (uint8_t)r2;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 22)) = (uint8_t)r2;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23));
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 47));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 25)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 26)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 31)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 78));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 28)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 74));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 34)) = (uint16_t)r3;
    r0 = r6;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
