/*
 * app_fn_0835f644 -- S865 stock function at 0x0835F644.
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
 * cwork/fp-band1/sim/fn_0835f644__0835f644.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e884(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365210(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835f644(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835f644;
L0835f644:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = 0x04025B98u;
    r5 = r5 + r0;
    r6 = 0x000001B4u;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2));
    r6 = r6 * r8 + r4;
    r7 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 1412));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0835e884(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1403));
    r3 = (r3 & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1628)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (!fZ) {
        r1 = 0x00000005u;
    }
    r2 = r0;
    r0 = 0x000001B4u;
    r4 = r0 * r8 + r4;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1629)) = (uint8_t)r1;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1403)) = (uint8_t)r1;
    }
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1588)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1592)) = (uint16_t)r1;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1590)) = (uint16_t)r0;
    if (r3 == 0) goto L0835f6be;
L0835f6a4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0834aa88(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1576)) = (uint32_t)r0;
    r0 = ext_08365210(r0, r1, r2, r3);
L0835f6b2:
    r0 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0835f6be:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1576));
    r0 = ext_0834aa88(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1576)) = (uint32_t)r0;
    goto L0835f6b2;
    return r0;
}
