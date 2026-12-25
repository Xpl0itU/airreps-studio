/*
 * app_fn_08345cbc -- S865 stock function at 0x08345CBC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08345cbc__08345cbc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345982(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834598a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08345cbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08345cbc;
L08345cbc:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r3;
    r3 = 0x5D05u;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2;
    r2 = 0x00000F40u;
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r1;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = r4;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000004u;
    r0 = ext_08345982(r0, r1, r2, r3);
    r3 = 0x1424054Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r6 = r4 + 0x00000010u;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r3 == 0) goto L08345d44;
L08345cfa:
    r1 = 0x08329BDDu;
L08345cfc:
    r0 = r6;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_0834598a(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = r4 + 0x0000001Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r6 = 0x0000000Au;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08345d14:
    r4 = r6 ? (r5 / r6) : 0;
    r12 = r5 - r6 * r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r12;
    r1 += 1;
    r12 = r5;
    { int64_t _d = (int64_t)(r12) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000009u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    r5 = r4;
    r2 = r2 + 0x00000001u;
    if ((fC && !fZ)) goto L08345d14;
L08345d30:
    r3 = r3 + r7;
    r5 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08345d36:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345d48;
L08345d3a:
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08345d44:
    r1 = 0x08329BEBu;
    goto L08345cfc;
L08345d48:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += -1;
    { uint64_t _s = (uint64_t)(r4) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    r5 += 1;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08345d36;
    return r0;
}
