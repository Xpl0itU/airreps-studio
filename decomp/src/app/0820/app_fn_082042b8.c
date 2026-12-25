/*
 * app_fn_082042b8 -- S865 stock function at 0x082042B8.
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
 * cwork/fp-band1/sim/fn_082042b8__082042b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e643c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08203f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082042b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082042b8;
L082042b8:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r6 = r0;
    r2 = 0x000000A1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000000Cu;
    r7 = 0x00000094u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r5 = 0x1423206Cu;
    r2 = 0x0000008Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r7 = r4 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = r7 + 0x00000090u;
    r1 = r1 + r5;
    r5 = r5 + r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000009Au;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 140));
    r1 = 0x06063DA6u;
    r0 = 0x08338C6Cu;
    r3 = (r3 & 0x00000003u);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08203f18(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 144));
    r1 = 0x06063DECu;
    r0 = 0x08338C6Cu;
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4 + 0x00001840u;
    r3 = 0x08203E9Du;
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r4;
    r2 = 0x000000A1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000000Cu;
    r0 = r0 & 0xFFFFu;
    r0 = ext_081e643c(r0, r1, r2, r3);
    if (r0 == 0) goto L08204340;
L08204332:
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r0;
    r1 = 0x06063E37u;
    r0 = 0x08338C6Cu;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08204340:
    r1 = 0x06063E8Au;
    r0 = 0x08338C6Cu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
