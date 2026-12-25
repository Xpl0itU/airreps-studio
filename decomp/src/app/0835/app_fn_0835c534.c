/*
 * app_fn_0835c534 -- S865 stock function at 0x0835C534.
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
 * cwork/fp-band1/sim/fn_0835c534__0835c534.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e14c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835c534(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835c534;
L0835c534:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0402445Cu;
    r4 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = 0x0429770Cu;
    r2 = 0x000001B4u;
    r3 = r2 * r3 + r4;
    r0 = 0x00000015u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1412));
    r0 = ext_0834baf4(r0, r1, r2, r3);
    r2 = 0x14245CF6u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 538)) = (uint16_t)r7;
    r4 = 0xB0010000u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint16_t)r3;
    r0 = ext_0835e14c(r0, r1, r2, r3);
    r0 = r8 + 0x00000048u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388)) = (uint32_t)r6;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 36)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1664)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1665)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1672)) = (uint8_t)r3;
    r3 = 0x0000004Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1675)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = (r3 & ~0x00000030u);
    r3 = (r3 | 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1668));
    r3 = (r3 | 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1668)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1668));
    r3 = (r3 | 0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1668)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 492)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 496)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 500)) = (uint32_t)r3;
    r3 = 0x0271u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 504)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 264));
    r3 = 0x0FFFFFFCu;
    r1 = r1 & 0xFFFFu;
    { int64_t _d = (int64_t)(r1) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000EFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0835c600;
L0835c5d6:
    r1 = 0x00000AB0u - r1;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFFFu;
    r0 = (r3 & ~r0);
L0835c5e2:
    r0 = ext_0835e544(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x000000D7u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x040199C9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835c600:
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000F0u - r1;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 & 0xFFFFu;
    r0 = (r0 & ~0xF0000000u);
    goto L0835c5e2;
    return r0;
}
