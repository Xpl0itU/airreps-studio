/*
 * app_fn_08346e74 -- S865 stock function at 0x08346E74.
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
 * coverage 9/9 (full).
 * Joint steering drew 5 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08346e74__08346e74.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834730c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346e74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08346e74;
L08346e74:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0 + 0x0000001Bu;
    r5 = (r5 & ~0x00000003u);
    r6 = r0;
    r0 = r5;
    r7 = lr_;
    r8 = r1;
    r0 = ext_0834730c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08346eb4;
L08346e90:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000008u;
    }
    if (!fZ) {
        r8 = 0x00000002u;
    }
    r1 = r5;
    r3 = r7;
    r2 = r8;
    r0 = ext_08346e0c(r0, r1, r2, r3);
    r5 = r0;
L08346eaa:
    if (r4 == 0) goto L08346eea;
L08346eac:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08346eb4:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08346ee4;
L08346eba:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060C2D76u;
    r3 = r6;
    r0 = ext_08366168(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0834730c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08346ee4;
L08346ed2:
    r2 = r8;
    r1 = r5;
    r3 = r7;
    r0 = ext_08346e0c(r0, r1, r2, r3);
    r8 = 0xFFFFu;
    r5 = r0;
    goto L08346eaa;
L08346ee4:
    r8 = 0xFFFFu;
    r5 = r4;
L08346eea:
    *(volatile uint32_t *)((_frame + 992)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r7;
    r1 = 0x06055B6Au;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L08346eac;
    return r0;
}
