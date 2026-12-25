/*
 * app_fn_0835833c -- S865 stock function at 0x0835833C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0835833c__0835833c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834bc10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834c2fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e4e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e814(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835833c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835833c;
L0835833c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 347));
    r4 = r0;
    if (r3 != 0) goto L08358350;
L08358348:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 52)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0835836e;
L08358350:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083583f2;
L08358358:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = 0x060CD8D9u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0835e4e0(r0, r1, r2, r3);
L0835836e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    { uint64_t _s = (uint64_t)(r0) + (0x0000006Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000006Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r5 = r4 + 0x00000040u;
    r0 = ext_0835e814(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = r5;
    r0 = ext_0835ea44(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083583f2;
L0835838c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    if (r3 != 0) goto L083583f2;
L08358392:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 108));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r3 = 0x04E2u;
    r0 = r5;
    r6 = r4;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    r0 = ext_0835ea44(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0834bc10(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 80;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000028u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = ext_0834c2fc(r0, r1, r2, r3);
    r2 = r5;
    r1 = r6;
    r0 = 0x00000082u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0835e6f4(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 322));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint8_t)r3;
    if ((fC && !fZ)) goto L083583ee;
L083583e8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083583f2;
L083583ee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint8_t)r3;
L083583f2:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
