/*
 * app_fn_0822db24 -- S865 stock function at 0x0822DB24.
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
 * cwork/fp-band1/sim/fn_0822db24__0822db24.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dd994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd9a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822db24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822db24;
L0822db24:
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r0 = ext_081dd994(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 992));
    r2 = *(volatile uint8_t *)((_frame + 993));
    r0 = *(volatile uint16_t *)((_frame + 994));
    r1 = *(volatile uint8_t *)((_frame + 998));
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000022u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)((_frame + 996));
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r2;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 - 0x00000023u;
    }
    if ((fC && !fZ)) {
        r2 = r2 + 0x00000001u;
    }
    if ((!fC || fZ)) {
        r3 = r3 + 0x00000019u;
    }
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000024u;
    r1 = *(volatile uint16_t *)((_frame + 1000));
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r2;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    }
    *(volatile uint16_t *)((_frame + 1012)) = (uint16_t)r1;
    r0 = ext_081dd9a6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 1012));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1004));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1005));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1006));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1007));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1008));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x060918C3u;
    r3 = *(volatile uint8_t *)((_frame + 1010));
    r0 = 0x08339158u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
