/*
 * app_fn_082b9bf0 -- S865 stock function at 0x082B9BF0.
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
 * cwork/fp-band1/sim/fn_082b9bf0__082b9bf0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abf16(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af3ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b9bf0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b9bf0;
L082b9bf0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r8 = r1;
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000021u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    r6 = r3;
    r0 = ext_082abf16(r0, r1, r2, r3);
    if (r0 == 0) goto L082b9c66;
L082b9c06:
    r3 = r0;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 2;
    r4 = r4 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r6;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b9c5e;
L082b9c22:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = 0x142422A4u;
    if (r6 != 0) goto L082b9c6a;
L082b9c2c:
    r6 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 120)));
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 130)));
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r3);
    r1 = r1 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r1;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 122)));
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 124)));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000002u;
    }
    if (!fZ) {
        r3 = 0x00000000u;
    }
    { int64_t _d = (int64_t)(r1) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r6)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000001u);
    }
L082b9c56:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)((_frame + 1024)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
L082b9c5e:
    r1 = r5;
    r0 = ext_082af3ec(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b9c66:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b9c6a:
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 130)));
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r1);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 126));
    r3 = r3 + r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 112));
    r2 = (r3 & 0x00000002u);
    r3 = (r3 >> 2) & 0x00000001u;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b9c56;
    return r0;
}
