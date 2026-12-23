/*
 * app_fn_082f81a0 -- S865 stock function at 0x082F81A0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 44 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 17/17 (full).
 * Joint steering drew 9 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082f81a0__082f81a0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f81a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f81a0;
L082f81a0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Du)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082f81ea;
L082f81a8:
    switch (r0) {
    case 0: goto L082f81f8;
    case 1: goto L082f81ba;
    case 2: goto L082f81be;
    case 3: goto L082f81c2;
    case 4: goto L082f81d2;
    case 5: goto L082f81d6;
    case 6: goto L082f81da;
    case 7: goto L082f81ea;
    case 8: goto L082f81c6;
    case 9: goto L082f81ca;
    case 10: goto L082f81ce;
    case 11: goto L082f81de;
    case 12: goto L082f81e2;
    case 13: goto L082f81e6;
    default: return r0; }
L082f81ba:
    r0 = 0x00000056u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082f81bc:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f81be:
    r0 = 0x00000057u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81c2:
    r0 = 0x00000058u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81c6:
    r0 = 0x00000059u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81ca:
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81ce:
    r0 = 0x0000005Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81d2:
    r0 = 0x0000006Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81d6:
    r0 = 0x00000070u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81da:
    r0 = 0x00000071u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81de:
    r0 = 0x00000074u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81e2:
    r0 = 0x00000075u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81e6:
    r0 = 0x00000076u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81ea:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x06098C37u;
    r0 = ext_08235958(r0, r1, r2, r3);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
L082f81f8:
    r0 = 0x00000055u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f81bc;
    return r0;
}
