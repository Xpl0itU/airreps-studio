/*
 * app_fn_082df244 -- S865 stock function at 0x082DF244.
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
 * cwork/fp-band1/sim/fn_082df244__082df244.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082df244(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082df244;
L082df244:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = 0x14245EB8u;
    r0 = r0 + r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 28)));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint8_t)r1;
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 29)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29)) = (uint8_t)r1;
    r6 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 31)));
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 30)));
    r4 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 32)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 30)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r2;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 22)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint16_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 26));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint16_t)r4;
    r0 = 0x1A48u;
    r4 = 0x04026C30u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint32_t)r7;
    r4 = 0x060D00F6u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 988)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r6;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000A12u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r1 = r4 + 0x00000A88u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
