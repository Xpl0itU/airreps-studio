/*
 * app_fn_0821f2c0 -- S865 stock function at 0x0821F2C0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0821f2c0__0821f2c0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821eb68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821f2c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821f2c0;
L0821f2c0:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x06082A14u;
    r0 = 0x08338C88u;
    r4 = 0x14233CC4u;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0101u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r2 = 0x000000ACu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = 0x142346A8u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r3 = 0x1818u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x09D8u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14233CC4u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x1423469Cu;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r6 = 0x1817u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821f308:
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 + 0x00000001u;
    if (!fZ) goto L0821f32e;
L0821f310:
    r3 = 0x1836u;
    r2 = 0x1423469Cu;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821eb68(r0, r1, r2, r3);
    r1 = 0x0821EE65u;
    r0 = 0x00000039u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c770(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821f32e:
    r3 = r3 + r6;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = r4;
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = r5 & 0xFFu;
    r0 = ext_0821eb68(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x000000FCu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000FCu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r5;
    goto L0821f308;
    return r0;
}
