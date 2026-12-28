/*
 * app_fn_0829b2b0 -- S865 stock function at 0x0829B2B0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 36 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0829b2b0__0829b2b0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd314(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829b2b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829b2b0;
L0829b2b0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0xB0010112u;
    r6 = 0xB1008034u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r5 = 0x5464937Du;
    r4 = 0x54647D64u;
    r3 = (r3 | 0x00400000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000015Au;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x0000002Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000184u;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r3 = 0xB1000254u;
    r2 = 0x1F041805u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x00031D00u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = r2 + 0x01000000u;
    { uint64_t _s = (uint64_t)(r2) + (0x0000001Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000001Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r3 = 0xB1008000u;
    r0 = 0xB1008008u;
    r1 = 0x00660094u;
    r2 = 0x00060032u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = 0x00F600C6u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 248)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 252)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 256)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 504)) = (uint32_t)r1;
    r1 = 0xB1008204u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r2 = 0xB1008208u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = r2 - 0x5C800000u;
    r3 = 0xB100800Cu;
    r2 = r2 - 0x001BE000u;
    r2 = r2 - 0x00000E85u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = r2 + 0x10000000u;
    r2 = r2 + 0x000C1000u;
    r2 = r2 + 0x00000211u;
    r1 = r1 - 0x4C800000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r1 = r1 - 0x000FE000u;
    r2 = 0x54648364u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r1 = r1 - 0x00000D5Fu;
    r2 = 0x003A543Au;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r0 = r0 - 0x4C800000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r1;
    r0 = r0 - 0x000FD000u;
    r1 = 0xB1008020u;
    r3 = 0x0049003Au;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r0 = r0 - 0x00000A7Bu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16)) = (uint32_t)r2;
    r1 = 0x64708DA5u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 216)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 220)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 224)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 228)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 232)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 236)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 472)) = (uint32_t)r5;
    r5 = 0xB1008210u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r4;
    r4 = 0xB1008218u;
    r5 = 0x545C937Du;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    r0 = 0xB100822Cu;
    r4 = 0x545C7D5Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r2;
    r2 = 0xB1008234u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    r3 = r3 + 0x1CE00000u;
    r2 = r2 - 0x000001C8u;
    r3 = r3 + 0x000B3000u;
    r1 = 0xB1008070u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x00140030u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 124)) = (uint32_t)r3;
    r3 = 0xB10080F0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x1034303Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 116)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 120)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 252)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 256)) = (uint32_t)r2;
    r2 = 0xB100826Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x000C0030u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 512)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 636)) = (uint32_t)r3;
    r3 = 0xB10082F0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0xB1000004u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x00002000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x00001800u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0xB1000080u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00400000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 132));
    r3 = (r3 & ~0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 132)) = (uint32_t)r3;
    r2 = 0xB0010000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 312));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 312)) = (uint8_t)r3;
    r0 = ext_081fd314(r0, r1, r2, r3);
    if (r0 == 0) goto L0829b42e;
L0829b426:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0829b42e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
