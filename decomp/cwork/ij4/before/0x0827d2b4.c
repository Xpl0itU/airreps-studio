/*
 * app_fn_0827d2b4 -- S865 stock function at 0x0827D2B4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 16/16 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0827d2b4__0827d2b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08279f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827cfe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827d018(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827d05c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827d2b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827d2b4;
L0827d2b4:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    r5 = r0;
    r7 = r2;
    r8 = r3;
L0827d2c0:
    if (r4 == 0) goto L0827d2c8;
L0827d2c2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827d2ea;
L0827d2c8:
    r0 = r5;
    r0 = ext_0827cfe8(r0, r1, r2, r3);
    r6 = r0;
L0827d2d0:
    if (r4 == 0) goto L0827d2e2;
L0827d2d2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 76));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827d2ee;
L0827d2dc:
    r0 = r5;
    r0 = ext_08279f7c(r0, r1, r2, r3);
L0827d2e2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827d2e4:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827d2ea:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0827d2c0;
L0827d2ee:
    r3 = r4 + 0x0000001Cu;
    r0 = r4 + 0x00000018u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_08281b4c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r2 = r7;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = r5;
    r0 = ext_0827d05c(r0, r1, r2, r3);
    if (r0 != 0) goto L0827d334;
L0827d318:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    if (r6 != 0) goto L0827d328;
L0827d320:
    r0 = r5;
    r0 = ext_0827d018(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827d328:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827d2e2;
L0827d32e:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = r8;
    goto L0827d2d0;
L0827d334:
    r0 = 0x03FFFFF1u;
    goto L0827d2e4;
    return r0;
}
