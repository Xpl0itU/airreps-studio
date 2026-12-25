/*
 * app_fn_08200d40 -- S865 stock function at 0x08200D40.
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
 * cwork/fp-band1/sim/fn_08200d40__08200d40.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201dfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08202058(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c232(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c256(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08200d40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08200d40;
L08200d40:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r4 = r0;
    r1 = 0x06060F48u;
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200dc2;
L08200d54:
    r6 = 0x14231F4Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r4;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = 0x14231F50u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 == 0) goto L08200d6e;
L08200d60:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08200d6e;
L08200d66:
    r0 = ext_0820c256(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L08200d6e:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r7 != 0) goto L08200d98;
L08200d72:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = 0x00000001u;
    }
    r3 = 0x000000ACu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)((int32_t)(int16_t)(r2 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r3);
    r0 = r2;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r0 = ext_0820c232(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    if (r0 == 0) goto L08200dc2;
L08200d8c:
    r2 = *(volatile uint32_t *)((_frame + 996));
    r1 = r7;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r5;
L08200d98:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_08202058(r0, r1, r2, r3);
    r0 = ext_08201dfc(r0, r1, r2, r3);
    r0 = ext_08201178(r0, r1, r2, r3);
    r2 = 0x0820087Du;
    r1 = 0x00000410u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08200dc2:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
