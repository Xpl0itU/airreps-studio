/*
 * app_fn_081f9548 -- S865 stock function at 0x081F9548.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 10 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081f9548__081f9548.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed10c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f9548(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f9548;
L081f9548:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 944)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r3;
    r3 = *(volatile uint8_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r5 = r1;
    r9 = r0;
    if (r0 != 0) goto L081f9568;
L081f955e:
    r7 = 0x03FFFFF1u;
L081f9560:
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f9568:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f955e;
L081f956c:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f955e;
L081f9574:
    r3 = 0x035Bu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 ? (r5 / r3) : 0;
    r10 = r9;
    r8 = r8 + 0x00000001u;
    r7 = r6;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
L081f9588:
    { int64_t _d = (int64_t)(r6) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r8)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081f9560;
L081f958c:
    r3 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r5;
    }
    r0 = r3 + 0x0000000Au;
    r0 = (r0 & ~0x00000003u);
    r11 = r3;
    r0 = ext_081ed0f0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f9604;
L081f95a6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r3;
    r1 = r10;
    r2 = r11;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000036u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r3 = r11 + 0x00000007u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    r0 = ext_0820c974(r0, r1, r2, r3);
    r5 = r5 - r11;
    r5 = r5 & 0xFFFFu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0602679Eu;
    *(volatile uint32_t *)((_frame + 936)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r11;
    *(volatile uint32_t *)((_frame + 928)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r8;
    r7 = r0;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r10 = r10 + r11;
    r0 = ext_081ed10c(r0, r1, r2, r3);
L081f9604:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L081f9588;
    return r0;
}
