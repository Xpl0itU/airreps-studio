/*
 * app_fn_082a2e30 -- S865 stock function at 0x082A2E30.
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
 * instruction stream (2 pointer-arg accesses, 2 arg fields, 0 global fields); 32 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 11/11 (full).
 * Joint steering drew 5 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): callee-return object field steering (E-PROV callret).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082a2e30__082a2e30.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb9d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a2e30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a2e30;
L082a2e30:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r4 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082a2e9c;
L082a2e44:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 != 0) goto L082a2ea4;
L082a2e48:
    r1 = r0 + 0x000002B0u;
    r0 = 0x00000046u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    if (r0 != 0) goto L082a2e92;
L082a2e56:
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r0 = 0x0000001Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    if (r0 != 0) goto L082a2e92;
L082a2e62:
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082a2e92;
L082a2e6c:
    r0 = r5;
    r0 = ext_082bb9d0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C51C3u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 594)) = (uint8_t)r3;
    r2 = r6;
    r0 = r6;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x00000047u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
L082a2e88:
    r0 = ext_082d0d90(r0, r1, r2, r3);
L082a2e8c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a2e92:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C51F4u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082a2e9c:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082a2e8c;
L082a2ea4:
    r2 = r4;
    r1 = 0x0000002Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a2e88;
    return r0;
}
