/*
 * app_fn_0828f75c -- S865 stock function at 0x0828F75C.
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
 * instruction stream (5 pointer-arg accesses, 3 arg fields, 0 global fields); 109 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 18/18 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0828f75c__0828f75c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a224(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ef2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f09c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f75c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828f75c;
L0828f75c:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r7 = r2;
    r5 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r0 = ext_0827a0c8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r7;
    r1 = 0x060343E5u;
    r0 = 0x0830F7D5u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000009u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f7b0;
L0828f784:
    if (r7 != 0) goto L0828f78e;
L0828f786:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 42));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f80c;
L0828f78e:
    r3 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = r6;
    r3 = r8;
    r2 = r7;
    r0 = r5;
    r0 = ext_0828ef2c(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0828f7f2;
L0828f7a2:
    r2 = r0;
    r1 = 0x06034345u;
    r0 = 0x0830F7D5u;
    r4 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L0828f7bc;
L0828f7b0:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f7c4;
L0828f7b4:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 64)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0828f7e0;
L0828f7bc:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828f7c4:
    { int64_t _d = (int64_t)(r6) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000006u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f7dc;
L0828f7c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 142));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f7d6;
L0828f7d0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 142)) = (uint8_t)r4;
    goto L0828f7bc;
L0828f7d6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 144)) = (uint32_t)r8;
    goto L0828f78e;
L0828f7dc:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f78e;
L0828f7e0:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f78e;
L0828f7e4:
    r1 = 0x14241914u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000044u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L0828f78e;
L0828f7f2:
    r2 = *(volatile uint32_t *)((_frame + 996));
    r0 = r5;
    r0 = ext_0827a224(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f7bc;
L0828f800:
    r2 = r7;
    r1 = r6;
    r0 = r5;
    r0 = ext_0828f09c(r0, r1, r2, r3);
    goto L0828f7bc;
L0828f80c:
    r4 = r7;
    goto L0828f7bc;
    return r0;
}
