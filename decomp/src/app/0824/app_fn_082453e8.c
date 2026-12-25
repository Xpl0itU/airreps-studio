/*
 * app_fn_082453e8 -- S865 stock function at 0x082453E8.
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
 * cwork/fp-band1/sim/fn_082453e8__082453e8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08244ae2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244e84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082453e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082453e8;
L082453e8:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (r0 & 0x00000001u);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r4 = (r0 & 0x00000004u);
    r3 = (r0 & 0x00000002u);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x08316E14u;
    r8 = 0x1423A680u;
    r10 = 0x1423A6B0u;
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r4;
    r6 = r5;
L08245414:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r5 & 0xFFu;
    if (!fZ) goto L0824542a;
L0824541a:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r6;
    }
    if (!fZ) {
        r0 = 0xFFFFFFFFu;
    }
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824542a:
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    if (r3 == 0) goto L0824546c;
L08245430:
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r5 << 2)));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 6));
    if (r1 == 0) goto L08245470;
L0824543a:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 6)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint8_t)r1;
    r0 = r7;
    r0 = ext_08244e84(r0, r1, r2, r3);
    if (r0 != 0) goto L0824545c;
L0824544e:
    r3 = 0x0000018Cu;
    r2 = 0x1423A752u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 6));
    r3 = r5 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3)) = (uint8_t)r1;
L0824545c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 11));
    r1 = r7;
    r0 = r10;
    r0 = ext_08244ae2(r0, r1, r2, r3);
L0824546c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08245414;
L08245470:
    r6 = 0xFFFFFFFFu;
    goto L0824546c;
    return r0;
}
