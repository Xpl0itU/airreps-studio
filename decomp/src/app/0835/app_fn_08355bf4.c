/*
 * app_fn_08355bf4 -- S865 stock function at 0x08355BF4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08355bf4__08355bf4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08355bcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e884(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08355bf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08355bf4;
L08355bf4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x0402445Cu;
    r2 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x000001B4u;
    r3 = r1 * r3 + r2;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r0 = ext_0834baf4(r0, r1, r2, r3);
    if (r4 != 0) goto L08355c1a;
L08355c10:
    r1 = 0x08330FDFu;
    r0 = 0x0832E881u;
    r2 = 0x000000EBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366848(r0, r1, r2, r3);
L08355c1a:
    r0 = r4;
    r0 = ext_08355bcc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    if (r3 != 0) goto L08355c2c;
L08355c24:
    r2 = 0x14245CF6u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint16_t)r3;
L08355c2c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0835e884(r0, r1, r2, r3);
    r5 = (r0 & ~0xF0000000u);
    r5 = (r5 & ~0x00000003u);
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (r1 & ~0xF0000000u);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r1 = (r1 & ~0x00000003u);
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    if (r0 != 0) goto L08355c82;
L08355c68:
    r3 = 0x040132C9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CD5B0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r0;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08355c82:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
