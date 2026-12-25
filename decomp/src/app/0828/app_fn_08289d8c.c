/*
 * app_fn_08289d8c -- S865 stock function at 0x08289D8C.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, 2026-12-25): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08289d8c__08289d8c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08289d8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08289d8c;
L08289d8c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = r7;
    r5 = 0x0832D5FCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x0000000Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08289d96:
    { int64_t _d = (int64_t)(r4) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000017u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289dac;
L08289d9a:
    if (r3 != 0) goto L08289dc4;
L08289d9c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint16_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r1;
    r0 = r3;
L08289da8:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    r7 = *(uint32_t *)(_frame + 1020);
    return r0;
L08289dac:
    r6 = r7 * r4;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r5));
    { int64_t _d = (int64_t)(r12) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r3)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289dc0;
L08289db8:
    r5 = r5 + r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    r7 = *(uint32_t *)(_frame + 1020);
    return r0;
L08289dc0:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08289d96;
L08289dc4:
    r0 = 0x03FFFFF1u;
    goto L08289da8;
    return r0;
}
