/*
 * app_fn_082fd61c -- S865 stock function at 0x082FD61C.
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
 * cwork/fp-band1/sim/fn_082fd61c__082fd61c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f91f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9218(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082fd61c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082fd61c;
L082fd61c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142470A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 539));
    r5 = r0;
    r6 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fd6b8;
L082fd62e:
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000004u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r0 = 0xFFFFDCD8u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000005u;
    *(volatile uint8_t *)((_frame + 953)) = (uint8_t)r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r5 = r0;
    }
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 954)) = (uint16_t)r5;
    *(volatile uint8_t *)((_frame + 924)) = (uint8_t)r3;
    if (r6 == 0) goto L082fd670;
L082fd666:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082fd670:
    r0 = ext_082f91f0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 954));
    r2 = *(volatile uint16_t *)((_frame + 956));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    if (r3 != 0) goto L082fd6ae;
L082fd682:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 536));
    r3 = (r3 & ~0x00000020u);
    r3 = r3 & 0xFFFFu;
L082fd68c:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 536)) = (uint16_t)r3;
    r0 = ext_082f9218(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06095D30u;
    r2 = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = 0x14208D18u;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000004u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L082fd6aa:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082fd6ae:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 536));
    r3 = (r3 | 0x00000020u);
    goto L082fd68c;
L082fd6b8:
    r0 = r3;
    r1 = 0x06095D30u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
    goto L082fd6aa;
    return r0;
}
