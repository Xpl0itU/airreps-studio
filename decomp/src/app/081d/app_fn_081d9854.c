/*
 * app_fn_081d9854 -- S865 stock function at 0x081D9854.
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
 * cwork/fp-band1/sim/fn_081d9854__081d9854.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d97f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0c90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d9854(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d9854;
L081d9854:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x0424B06Cu;
    r5 = 0x0424B1A0u;
    r0 = ext_081e0c90(r0, r1, r2, r3);
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000A000u;
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    r5 = r5 + 0x0000A000u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x000001E0u;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000058u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = r5 + 0x000001E0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint32_t)r3;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000280u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000084u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = r5 + 0x00000460u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132)) = (uint32_t)r3;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00001E00u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x000000B0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x04257400u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176)) = (uint32_t)r3;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000900u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x000000DCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x04257D00u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r3;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000800u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000108u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 240)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x04259108u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 264)) = (uint32_t)r3;
    r2 = 0x1420A258u;
    r1 = 0x081D91F1u;
    r3 = 0x00001C00u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
    r0 = ext_081d97f4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = r3;
    r0 = r3;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x1420A168u;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return ext_082665c0(r0, r1, r2, r3);
    return r0;
}
