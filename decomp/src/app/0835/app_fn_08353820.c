/*
 * app_fn_08353820 -- S865 stock function at 0x08353820.
 *
 * C conversion (Task GI, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GI run, 2026-12-23): this record entered Task GI as a
 * coverage-partial PASS of the GC/GE/GH formed runs.
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 4 global fields); 64 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Joint steering drew 2 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08353820__08353820.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834ac54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08353534(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083537dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08353820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08353820;
L08353820:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 94));
    if (r3 == 0) goto L0835387a;
L0835382a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3813));
    r0 = 0x0402445Cu;
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08353866;
L08353834:
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08353866;
L0835383a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3800));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08353866;
L08353842:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = (uint32_t)(uintptr_t)(_frame + 1000);
    r0 = ext_0834ac54(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 1004));
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    r3 = *(volatile uint32_t *)((_frame + 1000));
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r0 = ext_08353534(r0, r1, r2, r3);
L08353860:
    return r0; /* ldr pc, [sp..] */
L08353866:
    r3 = 0xB0010000u;
    r2 = 0x0000006Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x04011069u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r3;
    goto L08353860;
L0835387a:
    r0 = ext_083537dc(r0, r1, r2, r3);
    goto L08353860;
    return r0;
}
