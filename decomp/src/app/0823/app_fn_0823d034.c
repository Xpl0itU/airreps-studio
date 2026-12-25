/*
 * app_fn_0823d034 -- S865 stock function at 0x0823D034.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823d034__0823d034.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823d034(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823d034;
L0823d034:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1420768Cu;
    r5 = 0x14239E90u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r8 = r0;
    r3 = r0;
    r7 = r1;
    r0 = 0x08339238u;
    r1 = 0x0609D78Bu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r2 = 0x00000000u;
    r4 = 0x14239E48u;
    if (!fZ) goto L0823d0b0;
L0823d060:
    { int64_t _d = (int64_t)(r2) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000012u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d0a4;
L0823d064:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823d066:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = 0x14239ED8u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L0823d06e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14239E90u;
    r4 = 0x14239E48u;
    r3 = r2;
    r1 = r2;
L0823d078:
    { int64_t _d = (int64_t)(r1) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000012u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d0fa;
L0823d07c:
    r3 = r1 ? (r3 / r1) : 0;
    r2 = r1 ? (r2 / r1) : 0;
    r1 = 0x14239EE4u;
    r0 = 0x14239EE0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r1 = 0x14239EDCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x0609D826u;
    r0 = 0x08339238u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823d0a4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r8;
    r5 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
    r4 += 4;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0823d060;
L0823d0b0:
    { int64_t _d = (int64_t)(r6) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000004u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d0d0;
L0823d0b4:
    r3 = 0x14239EE0u;
    r0 = 0x14239EE4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
L0823d0bc:
    { int64_t _d = (int64_t)(r2) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000012u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d0c4;
L0823d0c0:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823d066;
L0823d0c4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r5 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    r4 += 4;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0823d0bc;
L0823d0d0:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d0f0;
L0823d0d4:
    r0 = 0x14239ED8u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000011u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r3;
    }
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r6 << 2))) = (uint32_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r6 << 2))) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    goto L0823d06e;
L0823d0f0:
    r1 = 0x0609D7E2u;
    r0 = 0x08339238u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0823d06e;
L0823d0fa:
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
    goto L0823d078;
    return r0;
}
