/*
 * app_fn_081d28c0 -- S865 stock function at 0x081D28C0.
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
 * cwork/fp-band1/sim/fn_081d28c0__081d28c0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1c24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d26bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d28c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d28c0;
L081d28c0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1420994Du;
    r5 = 0x14206D62u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r4 = r0;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000600u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000600u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000019Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r6 = 0x14206D64u;
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d295a;
L081d28fc:
    switch (r4) {
    case 0: goto L081d2904;
    case 1: goto L081d2926;
    case 2: goto L081d294c;
    case 3: goto L081d29bc;
    default: return r0; }
L081d2904:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1b78(r0, r1, r2, r3);
    r3 = 0x14209F25u;
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081d1c24(r0, r1, r2, r3);
    r3 = 0x14209AE4u;
    r1 = 0x06005ECDu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L081d291e:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d295a;
L081d2926:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1b78(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1b78(r0, r1, r2, r3);
    r3 = 0x14209F25u;
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081d1c24(r0, r1, r2, r3);
    r3 = 0x14209AE4u;
    r1 = 0x06005F0Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d291e;
L081d294c:
    r1 = 0x06005F47u;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = ext_081d0f54(r0, r1, r2, r3);
L081d295a:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d26bc(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x06005FCDu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x08339318u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000196u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000019Au;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000196u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = r2;
    r0 = 0x0000019Au;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r1 = 0x0600601Eu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 988)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d29bc:
    r1 = 0x06AEu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1b78(r0, r1, r2, r3);
    r3 = 0x14209F25u;
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081d1c24(r0, r1, r2, r3);
    r3 = 0x14209AE4u;
    r1 = 0x06005F91u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    goto L081d291e;
    return r0;
}
