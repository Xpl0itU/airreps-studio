/*
 * app_fn_081dedf8 -- S865 stock function at 0x081DEDF8.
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
 * cwork/fp-band1/sim/fn_081dedf8__081dedf8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dedf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dedf8;
L081dedf8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x06011075u;
    r5 = 0x08339318u;
    r4 = 0xA2080000u;
    r0 = ext_081de1dc(r0, r1, r2, r3);
    r1 = r6 + 0x000004B0u;
    r0 = r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 972)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x000004F7u;
    r0 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 972)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x0000054Au;
    r0 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r7;
    r1 = r6 + 0x000005A5u;
    r0 = r5;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 124));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 976)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r12;
    r1 = r6 + 0x00000600u;
    r0 = r5;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 976)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r12;
    r1 = r6 + 0x0000065Cu;
    r0 = r5;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 976)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r12;
    r1 = r6 + 0x000006AEu;
    r0 = r5;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    r0 = ext_081de1dc(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r3 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r8;
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r1;
    r0 = r5;
    r1 = r6 + 0x00000701u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 160));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 972)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 980)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r4;
    r1 = r6 + 0x00000759u;
    r0 = r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = r7;
    r1 = r6 + 0x000007C1u;
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
    return r0;
}
