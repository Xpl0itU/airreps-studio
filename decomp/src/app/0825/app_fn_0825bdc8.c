/*
 * app_fn_0825bdc8 -- S865 stock function at 0x0825BDC8.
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
 * cwork/fp-band1/sim/fn_0825bdc8__0825bdc8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825ce80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825cea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825bdc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825bdc8;
L0825bdc8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423B29Du;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    if (fZ) goto L0825bde8;
L0825bdd8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000007u;
    r0 = 0x0000FB00u;
    r0 = ext_081e640c(r0, r1, r2, r3);
L0825bde8:
    r0 = ext_08263b0c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 999));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825bdfa;
L0825bdf4:
    r0 = r3;
    r0 = ext_0825cea4(r0, r1, r2, r3);
L0825bdfa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825be34;
L0825be00:
    r2 = 0x08317880u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xF202u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = 0xF203u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825be2c:
    r0 = ext_0825ce80(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825be34:
    r2 = 0x0831788Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xF202u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = 0xF203u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825be2c;
    return r0;
}
