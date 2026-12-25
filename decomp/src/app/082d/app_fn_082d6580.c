/*
 * app_fn_082d6580 -- S865 stock function at 0x082D6580.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 40 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Joint steering drew 5 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d6580__082d6580.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d64a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d6580(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d6580;
L082d6580:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = ext_083096f0(r0, r1, r2, r3);
    r2 = r4 + 0x00000008u;
    r0 = r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ext_08309720(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
    if (r0 == 0) goto L082d65a8;
L082d659e:
    r0 = r4;
    r0 = ext_082d64a8(r0, r1, r2, r3);
L082d65a4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d65da;
L082d65a8:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000018u;
    r0 = 0x09C4u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ext_083095d0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = 0x04E2u;
    r2 = *(volatile uint32_t *)((_frame + 988));
    r0 = ext_083095d0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000018u;
    r0 = ext_08309720(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d65a4;
L082d65cc:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = ext_08309720(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d659e;
L082d65d8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d65da:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
