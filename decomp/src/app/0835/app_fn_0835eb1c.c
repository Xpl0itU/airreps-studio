/*
 * app_fn_0835eb1c -- S865 stock function at 0x0835EB1C.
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
 * cwork/fp-band1/sim/fn_0835eb1c__0835eb1c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835eb1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835eb1c;
L0835eb1c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0xB0010000u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 468));
    r4 = (r4 & 0x00000007u);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835eb42;
L0835eb2c:
    r3 = 0x14245FFCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 448)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L0835eb38:
    r3 = 0xB0010000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 468)) = (uint8_t)r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835eb42:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835eb54;
L0835eb46:
    r3 = 0x14245FFCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 456)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    goto L0835eb38;
L0835eb54:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835eb66;
L0835eb58:
    r3 = 0x14245FFCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 464)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    goto L0835eb38;
L0835eb66:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x06056966u;
    r3 = r4;
    r0 = ext_08366168(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1540));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1548));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1556));
    r2 = r2 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 1000)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r1;
    r3 = r3 & 0xFFFFu;
    r1 = 0x060CFF57u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r0 = 0x0832E881u;
    r1 = 0x08331212u;
    r2 = 0x0000006Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366848(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835eb38;
    return r0;
}
