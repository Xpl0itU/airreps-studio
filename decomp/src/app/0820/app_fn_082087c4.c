/*
 * app_fn_082087c4 -- S865 stock function at 0x082087C4.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 7 global fields); 110 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Joint steering drew 7 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1); pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082087c4__082087c4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082083b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c232(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082087c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082087c4;
L082087c4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x142328ECu;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r2 == 0) goto L082087e6;
L082087d8:
    r1 = 0x0606A6E3u;
    r0 = 0x083392FCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
L082087e2:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082087e6:
    r1 = 0x0606A72Du;
    r0 = 0x083392FCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000180u;
    r0 = ext_0820c232(r0, r1, r2, r3);
    r4 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082087e2;
L082087fe:
    r3 = 0x00001800u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r3 = 0x0820901Du;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 976);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r5;
    r0 = ext_082083b0(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0820882e;
L08208822:
    r1 = 0x0606A770u;
    r2 = r5;
L08208826:
    r0 = 0x083392FCu;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L082087e2;
L0820882e:
    r3 = 0x1801u;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x08208F21u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 976);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r4;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r5;
    r0 = ext_082083b0(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L08208858;
L08208852:
    r1 = 0x0606A7C8u;
    r2 = r5;
    goto L08208826;
L08208858:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r3 + 0x00000048u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 26)) = (uint8_t)r2;
    r2 = r3 + 0x000000E8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 62)) = (uint8_t)r2;
    r2 = r3 + 0x00000168u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 258)) = (uint8_t)r5;
    goto L082087e2;
    return r0;
}
