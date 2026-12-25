/*
 * app_fn_08358b96 -- S865 stock function at 0x08358B96.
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
 * cwork/fp-band1/sim/fn_08358b96__08358b96.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08361208(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361478(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08358b96(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08358b96;
L08358b96:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 216));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 100));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 68));
    r8 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 68)) + 4);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x0000002Cu;
    }
    if (!fZ) {
        r3 = r3 + 0x00000034u;
    }
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    r6 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 80)) + 4);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = r2;
    }
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    /* ittee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 103));
    }
    if (fZ) {
        r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 109));
    }
    if (!fZ) {
        r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 104));
    }
    if (!fZ) {
        r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 110));
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = r5;
    }
    if (r2 != 0) goto L08358c08;
L08358bd2:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r4 ? (r5 / r4) : 0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8)) + 4) = r2;
    r5 = r5 - r4 * r3;
    r5 = r5 & 0xFFu;
L08358be2:
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08358bf6;
L08358be8:
    r1 = r9 + 0xFFFFFFFFu;
    r2 = r8;
    r1 = r1 & 0xFFFFu;
    r0 = r8;
    r0 = ext_08361208(r0, r1, r2, r3);
L08358bf6:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r4 = r4 ? (r7 / r4) : 0;
    r4 = r7 - r5 * r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r4;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08358c08:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08358c1a;
L08358c0c:
    r2 = r8;
    r1 = r4;
    r0 = r3;
    r0 = ext_08361478(r0, r1, r2, r3);
    r5 = r0 & 0xFFu;
    goto L08358be2;
L08358c1a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08358be2;
    return r0;
}
