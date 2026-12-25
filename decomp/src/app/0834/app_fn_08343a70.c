/*
 * app_fn_08343a70 -- S865 stock function at 0x08343A70.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 36/36 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08343a70__08343a70.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083661c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366418(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366758(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366768(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083667b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08343a70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08343a70;
L08343a70:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r6 = 0x14202AECu;
    r0 = ext_08366578(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r6;
    r9 = 0x0000000Eu;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08343a8c:
    { int64_t _d = (int64_t)(r5) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b08;
L08343a90:
    r3 = *(volatile uint8_t *)((_frame + 983));
    if (r3 != 0) goto L08343a9e;
L08343a96:
    r0 = 0x00000012u;
    r0 = ext_083667b8(r0, r1, r2, r3);
L08343a9e:
    r3 = *(volatile uint8_t *)((_frame + 984));
    if (r3 != 0) goto L08343aac;
L08343aa4:
    r0 = 0x0000001Au;
    r0 = ext_083667b8(r0, r1, r2, r3);
L08343aac:
    r3 = *(volatile uint8_t *)((_frame + 985));
    if (r3 != 0) goto L08343aba;
L08343ab2:
    r0 = 0x0000002Au;
    r0 = ext_083667b8(r0, r1, r2, r3);
L08343aba:
    r3 = *(volatile uint8_t *)((_frame + 981));
    if (r3 != 0) goto L08343ac4;
L08343ac0:
    r0 = ext_08366758(r0, r1, r2, r3);
L08343ac4:
    r3 = 0x142094ABu;
    r2 = *(volatile uint8_t *)((_frame + 982));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343ad6;
L08343ad0:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366768(r0, r1, r2, r3);
L08343ad6:
    r3 = *(volatile uint8_t *)((_frame + 986));
    if (r3 != 0) goto L08343ae4;
L08343adc:
    r0 = 0x00000015u;
    r0 = ext_083667b8(r0, r1, r2, r3);
L08343ae4:
    r3 = *(volatile uint8_t *)((_frame + 987));
    if (r3 != 0) goto L08343af2;
L08343aea:
    r0 = 0x0000001Du;
    r0 = ext_083667b8(r0, r1, r2, r3);
L08343af2:
    r3 = *(volatile uint8_t *)((_frame + 988));
    if (r3 != 0) goto L08343b00;
L08343af8:
    r0 = 0x0000002Du;
    r0 = ext_083667b8(r0, r1, r2, r3);
L08343b00:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08343b08:
    r0 = r5 & 0xFFu;
    r0 = ext_083661c8(r0, r1, r2, r3);
    r7 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r0 = ext_08366418(r0, r1, r2, r3);
    if (r0 == 0) goto L08343b32;
L08343b18:
    r3 = r9 * r5 + r8;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r2 = (r3 & 0x00000007u);
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b4c;
L08343b26:
    r3 = (r3 & 0x00000038u);
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b38;
L08343b2e:
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r4;
L08343b32:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08343a8c;
L08343b38:
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b42;
L08343b3c:
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r4;
    goto L08343b32;
L08343b42:
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b32;
L08343b46:
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r4;
    goto L08343b32;
L08343b4c:
    _res = (r3 & 0x00000006u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b58;
L08343b52:
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r4;
    goto L08343b32;
L08343b58:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b32;
L08343b5c:
    r3 = (r3 & 0x00000038u);
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r4;
    if (!fZ) goto L08343b6e;
L08343b68:
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r4;
    goto L08343b32;
L08343b6e:
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08343b78;
L08343b72:
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r4;
    goto L08343b32;
L08343b78:
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r4;
    }
    goto L08343b32;
    return r0;
}
