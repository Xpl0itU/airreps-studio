/*
 * app_fn_08238dbc -- S865 stock function at 0x08238DBC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08238dbc__08238dbc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7a14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08238dbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08238dbc;
L08238dbc:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    r5 = r0;
    r4 = r1;
    if (r3 != 0) goto L08238dd6;
L08238dce:
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d7a14(r0, r1, r2, r3);
L08238dd6:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 213)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000100u;
    }
    if (!fZ) {
        r2 = 0x00000104u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r2;
    r2 = 0xBB80u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r2;
    r2 = 0x00030200u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 208)) = (uint32_t)r2;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000106u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint32_t)r2;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    r2 = 0x000003E8u;
    r2 = r0 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    r2 = r0 ? (r2 / r0) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 211)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 208)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 46));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 210)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 112)) + 4) = r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 212)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    if (r0 == 0) goto L08238e88;
L08238e7c:
    r1 = r4 + 0x00000010u;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08238e88:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
