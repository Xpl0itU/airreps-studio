/*
 * app_fn_0833b714 -- S865 stock function at 0x0833B714.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0833b714__0833b714.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833feb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833b714(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833b714;
L0833b714:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0424944Cu;
    r2 = 0xE000E000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3336)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3344)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3348)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3352)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3353)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3354)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3359)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3360)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3362)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 27));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3363)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3364)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3464)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3568)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3580)) = (uint32_t)r1;
    r2 = 0xE0001000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 56)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 72));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 68)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 72)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 80)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 84)) = (uint32_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 88)) = (uint32_t)r3;
    r2 = 0x04249424u;
    r3 = 0xE000EF30u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r2 = 0x0424942Cu;
    r3 = 0xE0100000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r2;
    r2 = 0x04249444u;
    r3 = r3 - 0x00002000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r0 = ext_0833feb0(r0, r1, r2, r3);
    r3 = 0x04249364u;
    r2 = 0x04249374u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(uint32_t *)(_frame + 960) = r0;
    *(uint32_t *)(_frame + 964) = r1;
    *(uint32_t *)(_frame + 968) = r2;
    *(uint32_t *)(_frame + 972) = r3;
    *(uint32_t *)(_frame + 976) = r4;
    *(uint32_t *)(_frame + 980) = r5;
    *(uint32_t *)(_frame + 984) = r6;
    *(uint32_t *)(_frame + 988) = r7;
    *(uint32_t *)(_frame + 992) = r8;
    *(uint32_t *)(_frame + 996) = r9;
    *(uint32_t *)(_frame + 1000) = r10;
    *(uint32_t *)(_frame + 1004) = r11;
    *(uint32_t *)(_frame + 1008) = r12;
    *(uint32_t *)(_frame + 1012) = lr_;
    r2 = r3;
    r0 = r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    /* msr xpsr_nzcvq, r1 (modelled no-op) */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    /* msr primask, r1 (modelled no-op) */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    /* msr faultmask, r1 (modelled no-op) */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    /* msr basepri, r1 (modelled no-op) */
    r0 = *(uint32_t *)(_frame + 960);
    r1 = *(uint32_t *)(_frame + 964);
    r2 = *(uint32_t *)(_frame + 968);
    r3 = *(uint32_t *)(_frame + 972);
    r4 = *(uint32_t *)(_frame + 976);
    r5 = *(uint32_t *)(_frame + 980);
    r6 = *(uint32_t *)(_frame + 984);
    r7 = *(uint32_t *)(_frame + 988);
    r8 = *(uint32_t *)(_frame + 992);
    r9 = *(uint32_t *)(_frame + 996);
    r10 = *(uint32_t *)(_frame + 1000);
    r11 = *(uint32_t *)(_frame + 1004);
    r12 = *(uint32_t *)(_frame + 1008);
    lr_ = *(uint32_t *)(_frame + 1012);
    r1 = 0x04249388u;
    r2 = 0xE000E100u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0833b828:
    { int64_t _d = (int64_t)(r3) - (0x00000025u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000025u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833b836;
L0833b82c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833b836:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r2) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r0 << 2)));
    r0 = r0 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 768)) = (uint8_t)r0;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0833b828;
    return r0;
}
