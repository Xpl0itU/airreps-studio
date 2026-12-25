/*
 * app_fn_08245924 -- S865 stock function at 0x08245924.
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
 * cwork/fp-band1/sim/fn_08245924__08245924.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08245278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245292(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824554c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082455be(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082458c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08246ff4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245924(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08245924;
L08245924:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423A6B0u;
    r0 = ext_08246ff4(r0, r1, r2, r3);
    r3 = 0x1423A644u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 56)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 54)) = (uint8_t)r6;
    r7 = 0x0B7Fu;
    r0 = ext_08245278(r0, r1, r2, r3);
    r3 = r5;
    r2 = r6;
    r1 = r6;
    r0 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 158)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 162)) = (uint16_t)r7;
    r0 = ext_08245604(r0, r1, r2, r3);
    r2 = r5;
    r1 = r6;
    r0 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 554)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 556)) = (uint8_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 558)) = (uint16_t)r7;
    r0 = ext_082455be(r0, r1, r2, r3);
    r3 = 0x00000102u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 950)) = (uint16_t)r3;
    r0 = r4;
    r3 = 0x0D3Fu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 954)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 952)) = (uint8_t)r5;
    r0 = ext_082458c8(r0, r1, r2, r3);
    r3 = 0x0101u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    r3 = 0x1423A680u;
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r0 = ext_0824554c(r0, r1, r2, r3);
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08245292(r0, r1, r2, r3);
    r0 = r6;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
