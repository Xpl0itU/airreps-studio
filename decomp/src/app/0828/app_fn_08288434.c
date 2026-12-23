/*
 * app_fn_08288434 -- S865 stock function at 0x08288434.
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
 * instruction stream (4 pointer-arg accesses, 3 arg fields, 0 global fields); 32 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Joint steering drew 4 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): callee-return object field steering (E-PROV callret).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08288434__08288434.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287b64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287c2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08288434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08288434;
L08288434:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r5 = r1;
    r6 = r3;
    r0 = ext_08287b64(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08288486;
L08288448:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 29));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08288486;
L0828844e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08288482;
L08288456:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x0501u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 49));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r0 = ext_08288310(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r1 = r4;
    r0 = r7;
    r0 = ext_08287c2c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
L08288482:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08288488;
L08288486:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08288488:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
