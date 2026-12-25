/*
 * app_fn_0823cf28 -- S865 stock function at 0x0823CF28.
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
 * cwork/fp-band1/sim/fn_0823cf28__0823cf28.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823cf28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823cf28;
L0823cf28:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14239EDCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r7 = r0;
    r3 = r0;
    r6 = r1;
    r0 = 0x08339238u;
    r1 = 0x0609D6A7u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x14239E48u;
    r0 = r4;
    r4 = 0x14239E90u;
    if (r5 != 0) goto L0823cf98;
L0823cf4c:
    { int64_t _d = (int64_t)(r5) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000012u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823cf8c;
L0823cf50:
    r2 = 0x14239ED8u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L0823cf58:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14239E90u;
    r4 = 0x14239E48u;
    r3 = r2;
    r1 = r2;
L0823cf62:
    { int64_t _d = (int64_t)(r1) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000012u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823cff6;
L0823cf66:
    r3 = r1 ? (r3 / r1) : 0;
    r2 = r1 ? (r2 / r1) : 0;
    r1 = 0x14239EE4u;
    r0 = 0x14239EE0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r1 = 0x1420768Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x0609D740u;
    r0 = 0x08339238u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823cf8c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
    r4 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r6;
    r2 += 4;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0823cf4c;
L0823cf98:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823cfc2;
L0823cf9c:
    r3 = 0x14239EE0u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x14239EE4u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823cfa6:
    { int64_t _d = (int64_t)(r3) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000012u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823cfb6;
L0823cfaa:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r3 = 0x14239ED8u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    goto L0823cf58;
L0823cfb6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r1;
    r4 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r5;
    r2 += 4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0823cfa6;
L0823cfc2:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823cfea;
L0823cfc6:
    r1 = 0x14239ED8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2))) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2))) = (uint32_t)r7;
    r2 = r3 + 0x00000001u;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    }
    r3 = 0x00000002u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    goto L0823cf58;
L0823cfea:
    r1 = 0x0609D6FDu;
    r0 = 0x08339238u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0823cf58;
L0823cff6:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    r3 = r3 + r5;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 4;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r2 + r5;
    goto L0823cf62;
    return r0;
}
