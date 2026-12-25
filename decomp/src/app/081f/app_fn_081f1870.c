/*
 * app_fn_081f1870 -- S865 stock function at 0x081F1870.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 107 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081f1870__081f1870.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed10c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08226b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082272a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f1870(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f1870;
L081f1870:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint32_t *)((_frame + 1024));
    r10 = *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 884)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 884)) + 4) = r10;
    r6 = r0;
    r7 = r1;
    r8 = r2;
    r1 = 0x06022CE2u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3;
    r3 = r0;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f18d0;
L081f189c:
    r0 = r5 + 0x0000000Cu;
    r0 = ext_081ed0f0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f191c;
L081f18a8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint16_t)r5;
    r2 = r5;
    r1 = r9;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5 + 0x0000000Au;
    r1 = r4;
    r0 = r3;
    r0 = ext_082272a0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081ed10c(r0, r1, r2, r3);
L081f18d0:
    r0 = r5;
    r0 = ext_081ed0f0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f192c;
L081f18da:
    r2 = r5;
    r1 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000005Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0xFF01u;
    *(volatile uint16_t *)((_frame + 904)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000014u;
    r3 = 0x081F180Du;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r10;
    r0 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 908)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 908)) + 4) = r8;
    *(volatile uint16_t *)((_frame + 906)) = (uint16_t)r5;
    *(volatile uint8_t *)((_frame + 916)) = (uint8_t)r7;
    *(volatile uint8_t *)((_frame + 918)) = (uint8_t)r6;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r0 = ext_08226b20(r0, r1, r2, r3);
L081f1916:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f191c:
    r1 = 0x06022D56u;
    r2 = 0x0111u;
    r0 = r1 + 0x00000045u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L081f18d0;
L081f192c:
    r1 = 0x06022DC3u;
    r2 = 0x00000124u;
    r0 = r1 + 0x00000045u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
    goto L081f1916;
    return r0;
}
