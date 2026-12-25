/*
 * app_fn_08285a08 -- S865 stock function at 0x08285A08.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08285a08__08285a08.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082864fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286a88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286ad4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08285a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08285a08;
L08285a08:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r6 = r2;
    r5 = r1;
    if (r1 != 0) goto L08285a22;
L08285a14:
    r2 = 0x060E04BCu;
    r3 = 0x00000069u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Cu;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08285a22:
    if (r4 != 0) goto L08285a32;
L08285a24:
    r2 = 0x060E051Cu;
    r3 = 0x0000006Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Cu;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08285a32:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0603B710u;
    r0 = 0x0830F7BFu;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r7;
    r0 = ext_08286ad4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    if (r0 != 0) goto L08285a7a;
L08285a62:
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08286a88(r0, r1, r2, r3);
    r1 = 0x0603B6D2u;
    r7 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7BFu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r7 != 0) goto L08285ab2;
L08285a7a:
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r6;
    r0 = ext_08271100(r0, r1, r2, r3);
    r2 = 0x037Au;
    _res = (r0 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x029Bu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r2;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_082864fc(r0, r1, r2, r3);
L08285ab2:
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
