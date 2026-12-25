/*
 * app_fn_08363000 -- S865 stock function at 0x08363000.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08363000__08363000.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08363000(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08363000;
L08363000:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x00000102u;
    r0 = r0 + 0x00000102u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000114u;
    r0 = r4 + 0x00000114u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000011Cu;
    r0 = r4 + 0x0000011Cu;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000138u;
    r0 = r4 + 0x00000138u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 252));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 252)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 244));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 244)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 240));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 240)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 247));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 247)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 241));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 241)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 245));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 245)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 364));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 362));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 362)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 363));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 363)) = (uint8_t)r3;
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L083630c8;
L083630a4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 420));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 420)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 422));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 422)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 423));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 423)) = (uint8_t)r1;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r1 = 0x060D282Du;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
L083630c8:
    r3 = 0xFFFFFFFFu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000150u;
    r0 = r4 + 0x00000150u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 408)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08342ba0(r0, r1, r2, r3);
    return r0;
}
