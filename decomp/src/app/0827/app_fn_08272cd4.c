/*
 * app_fn_08272cd4 -- S865 stock function at 0x08272CD4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08272cd4__08272cd4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082722b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272bdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08272cd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272cd4;
L08272cd4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x0604A835u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r5 != 0) goto L08272cfc;
L08272cec:
    r2 = 0x060D6A63u;
    r3 = 0x035Bu;
    r1 = r2 + 0x00000049u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08272cfc:
    r3 = 0x14241518u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 348));
    if (r0 != 0) goto L08272d1c;
L08272d04:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r4;
    r1 = ~0xEF000000u;
    r0 = ext_082722b4(r0, r1, r2, r3);
L08272d10:
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08272d1c:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    if (r4 == 0) goto L08272d72;
L08272d34:
    r5 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)((_frame + 997)) = (uint8_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 999)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
L08272d6c:
    r0 = ext_08272bdc(r0, r1, r2, r3);
    goto L08272d10;
L08272d72:
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r1 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272d6c;
    return r0;
}
