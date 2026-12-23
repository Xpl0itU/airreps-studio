/*
 * app_fn_0828a224 -- S865 stock function at 0x0828A224.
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
 * instruction stream (3 pointer-arg accesses, 1 arg fields, 0 global fields); 79 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Joint steering drew 5 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0828a224__0828a224.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828be3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828be94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828a224(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a224;
L0828a224:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r3 = r0;
    r5 = r1;
    r0 = 0x0832D44Fu;
    r1 = 0x0602FCACu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a276;
L0828a23c:
    switch (r4) {
    case 0: goto L0828a284;
    case 1: goto L0828a290;
    case 2: goto L0828a296;
    case 3: goto L0828a2a0;
    case 4: goto L0828a2aa;
    case 5: goto L0828a248;
    case 6: goto L0828a27c;
    default: return r0; }
L0828a248:
    r1 = 0x08289FF5u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08285900(r0, r1, r2, r3);
    r1 = 0x0828A225u;
    r6 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08285900(r0, r1, r2, r3);
    if (r6 != 0) goto L0828a25e;
L0828a25c:
    if (r0 == 0) goto L0828a26c;
L0828a25e:
    r1 = 0x0602FE58u;
    r0 = 0x0832D44Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0828a268:
    r0 = 0x03FFFFF1u;
    goto L0828a278;
L0828a26c:
    r0 = ext_0828be3c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a268;
L0828a274:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r0;
L0828a276:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a278:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828a27c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0828be94(r0, r1, r2, r3);
    goto L0828a276;
L0828a284:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000083u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a288:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a276;
L0828a290:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000084u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a288;
L0828a296:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r1 = 0x00000085u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a288;
L0828a2a0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r1 = 0x00000086u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a288;
L0828a2aa:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000087u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a288;
    return r0;
}
