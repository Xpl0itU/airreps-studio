/*
 * app_fn_082cc780 -- S865 stock function at 0x082CC780.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082cc780__082cc780.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cc780(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cc780;
L082cc780:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 141));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 181)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 142));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 182)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 143));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 183)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 144));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 184)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 146));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 186)) = (uint16_t)r3;
    r5 = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 158));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 188)) = (uint8_t)r3;
    r4 = r0;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000009Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000009Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x000000BDu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000BDu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 273));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 197)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 274));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 198)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 275));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 199)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 284));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 201)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 286));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 203)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 288));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 205)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 290));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 207)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 292));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 209)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 294));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 211)) = (uint16_t)r3;
    r3 = 0x142422A4u;
    r1 = 0x142423C4u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 126));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 213)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 179)) = (uint16_t)r3;
    r0 = r4 + 0x000000D7u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309de0(r0, r1, r2, r3);
    return r0;
}
