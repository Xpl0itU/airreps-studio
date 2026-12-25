/*
 * app_fn_08267e78 -- S865 stock function at 0x08267E78.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 6 global fields); 114 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 5/5 (full).
 * Joint steering drew 2 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_08267e78__08267e78.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08267e78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08267e78;
L08267e78:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x14240558u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08267e94;
L08267e82:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) + 4);
    r0 = 0x0832A20Du;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L08267e94:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08267eae;
L08267e9a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267818(r0, r1, r2, r3);
L08267eae:
    return r0; /* ldr pc, [sp..] */
    return r0;
}
