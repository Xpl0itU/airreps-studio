/*
 * app_fn_0833b5ac -- S865 stock function at 0x0833B5AC.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 40 global fields); 35 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0833b5ac__0833b5ac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ffb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08340060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833b5ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833b5ac;
L0833b5ac:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x04249364u;
    r2 = 0x04249374u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(uint32_t *)(_frame + 952) = r0;
    *(uint32_t *)(_frame + 956) = r1;
    *(uint32_t *)(_frame + 960) = r2;
    *(uint32_t *)(_frame + 964) = r3;
    *(uint32_t *)(_frame + 968) = r4;
    *(uint32_t *)(_frame + 972) = r5;
    *(uint32_t *)(_frame + 976) = r6;
    *(uint32_t *)(_frame + 980) = r7;
    *(uint32_t *)(_frame + 984) = r8;
    *(uint32_t *)(_frame + 988) = r9;
    *(uint32_t *)(_frame + 992) = r10;
    *(uint32_t *)(_frame + 996) = r11;
    *(uint32_t *)(_frame + 1000) = r12;
    *(uint32_t *)(_frame + 1004) = lr_;
    r2 = r3;
    r0 = r2;
    r1 = 0; /* mrs xpsr: modelled 0 */
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    r0 += 4;
    r1 = 0; /* mrs primask: modelled 0 */
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    r0 += 4;
    r1 = 0; /* mrs faultmask: modelled 0 */
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    r0 += 4;
    r1 = 0; /* mrs basepri: modelled 0 */
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    r0 += 4;
    r1 = 0; /* mrs control: modelled 0 */
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    r0 = *(uint32_t *)(_frame + 952);
    r1 = *(uint32_t *)(_frame + 956);
    r2 = *(uint32_t *)(_frame + 960);
    r3 = *(uint32_t *)(_frame + 964);
    r4 = *(uint32_t *)(_frame + 968);
    r5 = *(uint32_t *)(_frame + 972);
    r6 = *(uint32_t *)(_frame + 976);
    r7 = *(uint32_t *)(_frame + 980);
    r8 = *(uint32_t *)(_frame + 984);
    r9 = *(uint32_t *)(_frame + 988);
    r10 = *(uint32_t *)(_frame + 992);
    r11 = *(uint32_t *)(_frame + 996);
    r12 = *(uint32_t *)(_frame + 1000);
    lr_ = *(uint32_t *)(_frame + 1004);
    r6 = 0xE000E100u;
    r5 = 0x04249388u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r1;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0833b5f6:
    { int64_t _d = (int64_t)(r4) - (0x00000025u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000025u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833b6c2;
L0833b5fa:
    r0 = ext_08340060(r0, r1, r2, r3);
    r2 = 0xE0100000u;
    r3 = 0x0424942Cu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r2 = 0xE00FE000u;
    r3 = 0x04249444u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = 0xE000EF30u;
    r3 = 0x04249424u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = 0xE000E000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = 0x0424944Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0xE000ED00u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 25));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 26));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 31));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 34));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 26)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 35));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 27)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 136));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
    r2 = 0xE000EDF0u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40)) = (uint32_t)r2;
    r2 = 0xE0001000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 60)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 68));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 72));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 80));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 84));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 88));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833b6c2:
    { uint64_t _s = (uint64_t)(r6) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 768));
    r0 = (uint32_t)((int32_t)(r4 << 24) >> 24);
    r3 = r3 & 0xFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r2 << 2))) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_0833ffb0(r0, r1, r2, r3);
    goto L0833b5f6;
    return r0;
}
