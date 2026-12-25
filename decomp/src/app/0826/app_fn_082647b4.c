/*
 * app_fn_082647b4 -- S865 stock function at 0x082647B4.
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
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 86 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Joint steering drew 7 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082647b4__082647b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826537c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082647b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082647b4;
L082647b4:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x083153CDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_083064d4(r0, r1, r2, r3);
    r1 = 0x0830B568u;
    r4 = r0;
    r2 = 0x00000408u;
    r0 = (uint32_t)(uintptr_t)(_frame + -16);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x0830E780u;
    r0 = r4;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L08264832;
L082647da:
    r1 = 0x083153CDu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083064d4(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x083106D7u;
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r4 = r0;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L08264810;
L082647f2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082647f4:
    r0 = ext_08265370(r0, r1, r2, r3);
L082647f8:
    r0 = (uint32_t)(uintptr_t)(_frame + -16);
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + -16);
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08264810:
    r1 = 0x083106DCu;
    r0 = r4;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L0826481e;
L0826481a:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082647f4;
L0826481e:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832950Cu;
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r1 = 0x00000400u;
    r0 = (uint32_t)(uintptr_t)(_frame + -16);
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L082647f8;
L08264832:
    r0 = ext_0826537c(r0, r1, r2, r3);
    r2 = 0x0832951Bu;
    r3 = r0;
    r1 = 0x00000400u;
    r0 = (uint32_t)(uintptr_t)(_frame + -16);
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    goto L082647f8;
    return r0;
}
