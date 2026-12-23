/*
 * app_fn_08345848 -- S865 stock function at 0x08345848.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 132 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Joint steering drew 2 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): global-array field steering (E-PROV arr).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08345848__08345848.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08344d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083669d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366a38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08345848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08345848;
L08345848:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14206DEFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L08345882;
L08345854:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_083669d8(r0, r1, r2, r3);
    r3 = 0x0830E3D4u;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4));
    r0 = r5;
    r0 = ext_08366a38(r0, r1, r2, r3);
    if (r0 != 0) goto L08345888;
L08345866:
    r3 = 0x14230088u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4));
    if (r2 != 0) goto L08345888;
L0834586c:
    r2 = 0x14208FE8u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r4));
    if (r2 != 0) goto L08345888;
L08345872:
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4)) = (uint8_t)r2;
    r0 = ext_08366b48(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08344d2c(r0, r1, r2, r3);
L08345882:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08345888:
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r0 = ext_08366b48(r0, r1, r2, r3);
    goto L08345882;
    return r0;
}
