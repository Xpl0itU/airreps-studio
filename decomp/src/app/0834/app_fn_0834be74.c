/*
 * app_fn_0834be74 -- S865 stock function at 0x0834BE74.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834be74__0834be74.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834b914(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e814(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834be74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834be74;
L0834be74:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04025B98u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 556));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 264));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = r6 + 0x00000210u;
    r0 = ext_0835e764(r0, r1, r2, r3);
    r3 = 0x04026C30u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834bee8;
L0834bea2:
    r3 = 0x3A98u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r0 = 0x00000001u;
    }
L0834beae:
    r4 = r0 & 0xFFu;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = r5 + 0x00000048u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_0835e814(r0, r1, r2, r3);
    r3 = 0x04026B98u;
    r0 = *(volatile uint32_t *)((_frame + 988));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834beec;
L0834beca:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = ext_0834b914(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000001F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000001F4u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = 0x00000000u;
    }
    if (!fC) {
        r0 = 0x00000001u;
    }
L0834beda:
    r3 = (r0 | r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000001u;
    }
    if (!fZ) {
        r0 = 0x00000000u;
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834bee8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834beae;
L0834beec:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 3800));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        r0 = 0x00000001u;
    }
    goto L0834beda;
    return r0;
}
