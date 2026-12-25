/*
 * app_fn_08362dac -- S865 stock function at 0x08362DAC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08362dac__08362dac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835f0b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08362ce0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08362dac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08362dac;
L08362dac:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 920));
    r3 = 0x09C4u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926)) = (uint16_t)r3;
    }
    r3 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1636));
    r1 = r1 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    if (fC) goto L08362dea;
L08362dd8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 928));
    r2 = r2 + 0x000009C4u;
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926)) = (uint16_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 928)) = (uint32_t)r1;
L08362dea:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1636));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 928));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926)) = (uint16_t)r1;
    r0 = ext_0835e544(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3)) = (uint8_t)r3;
    r3 = 0x04025F46u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 925));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r5;
    r0 = ext_0835f0b8(r0, r1, r2, r3);
    r3 = 0x0402445Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 926));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint16_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 876));
    if (r3 == 0) goto L08362e40;
L08362e32:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08362e40;
L08362e3a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 888));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08362e40:
    r2 = 0x04020709u;
    r1 = 0x04020981u;
    r0 = r5;
    r0 = ext_08362ce0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 924)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
