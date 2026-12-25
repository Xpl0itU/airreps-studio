/*
 * app_fn_082a0414 -- S865 stock function at 0x082A0414.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082a0414__082a0414.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cfcf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d06d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d07a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0a50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3550(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a0414(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a0414;
L082a0414:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0 + 0x00000334u;
    r4 = r0;
    r0 = r6;
    r0 = ext_08309530(r0, r1, r2, r3);
    r5 = r0;
L082a0424:
    if (r5 != 0) goto L082a0496;
L082a0426:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    if (r0 == 0) goto L082a0434;
L082a042c:
    r0 = ext_082d06d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r5;
L082a0434:
    r1 = r4 + 0x000002E8u;
    r0 = r4 + 0x000002B0u;
    r0 = ext_082d3550(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082d0a50(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 680));
    r0 = ext_082d1650(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d07a0(r0, r1, r2, r3);
    r4 = 0x14242DCCu;
    r0 = ext_082cfcf4(r0, r1, r2, r3);
    r5 = 0x00000003u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r4;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a0460:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a04a4;
L082a0468:
    r4 = 0x14242404u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2052));
    if (r3 == 0) goto L082a0484;
L082a0470:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424));
    r0 = ext_082d1650(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2052));
    r0 = ext_082d07a0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2052)) = (uint32_t)r5;
L082a0484:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    if (r0 == 0) goto L082a0490;
L082a0488:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116)) = (uint32_t)r3;
L082a0490:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r3;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a0496:
    r0 = r6;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_08308c80(r0, r1, r2, r3);
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082a0424;
L082a04a4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    if (r3 == 0) goto L082a04ca;
L082a04a8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684));
    if (r0 == 0) goto L082a04b8;
L082a04ae:
    r0 = ext_082d06d8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684)) = (uint32_t)r7;
L082a04b8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    r0 = ext_082d1650(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r0 = ext_082d07a0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = (uint32_t)r7;
L082a04ca:
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082a0460;
    return r0;
}
