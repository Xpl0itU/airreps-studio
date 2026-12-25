/*
 * app_fn_082db91c -- S865 stock function at 0x082DB91C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082db91c__082db91c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083093f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082db91c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082db91c;
L082db91c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0xB0010000u;
    r5 = 0x04297350u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1552));
    _res = (r1 & 0x0000020Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 >> 7) & 0x00000001u;
    r4 = r0;
    r6 = r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 973)) = (uint8_t)r3;
    if (fZ) goto L082db94a;
L082db93a:
    r3 = 0x14245CB0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r2;
L082db940:
    r0 = ext_08309650(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082db94a:
    r3 = 0x1831u;
    _res = (r1 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db940;
L082db952:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1552));
    r8 = 0x0FFFFFFCu;
    r3 = (r3 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 247)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083093f0(r0, r1, r2, r3);
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r0 = (r0 & r8);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r2 = 0x0121u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db98e;
L082db982:
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = (r0 & r8);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r0;
L082db98e:
    r3 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r1 = 0x4004u;
    _res = (r1 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db9c2;
L082db99c:
    r2 = 0x1830u;
    _res = (r6 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db940;
L082db9a4:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 969)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 970)) = (uint8_t)r2;
    r3 = (r3 >> 9) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 972)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082db9c2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    goto L082db940;
    return r0;
}
