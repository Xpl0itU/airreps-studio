/*
 * app_fn_082bacac -- S865 stock function at 0x082BACAC.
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
 * cwork/fp-band1/sim/fn_082bacac__082bacac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bacac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082bacac;
L082bacac:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r3 = r1;
    r4 = r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf634(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r9 = 0x060C742Fu;
    r1 = 0x00000076u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r2)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r8 = 0x0000000Bu;
L082bacde:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 & 0xFFu;
    if (!fZ) goto L082bacf2;
L082bace4:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082bacf2:
    r2 = r8 * r6;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 86));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 87));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r1;
    lr_ = r1 & 0xFFFFu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 90));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint16_t)r1;
    r10 = r1 & 0xFFFFu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r1;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 93));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint16_t)r12;
    r11 = r12 & 0xFFFFu;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 95));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r12;
    *(volatile uint32_t *)((_frame + 952)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 968)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 960)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = lr_;
    r3 = r6;
    *(volatile uint32_t *)((_frame + 976)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r12;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082bacde;
    return r0;
}
