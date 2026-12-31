/*
 * app_fn_082FD8AE -- S865 stock function at 0x082FD8AE.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FX, formed-input at stratum scale):
 * formed cases compared identical but the one-change-at-
 * a-time steering sweep could not draw the remaining
 * blocks. Task FZ widened the steering vocabulary to
 * JOINT values (tools/ft_formed.py): the predicates of
 * the branches gating each uncovered block were read off
 * the function's own compare instructions and solved
 * jointly over the derived structure's scalar fields,
 * globals, nested fields and scalar arguments, with
 * callee-return variation through the runner's call
 * model where an arm sits behind a call's return value.
 * Joint steering drew 1 case(s) (1 passed) with assignments over arg0; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 36 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082fd8ae__082fd8ae.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fbecc(uint32_t, uint32_t, uint32_t, uint32_t);
#ifdef PB_ANC_DELTA_HOOK
/* Task PB-B1 (PA-1): ANC-delta adjust entry of the Rust module
 * decomp/src/rust/anc_delta.rs; compiled only when a build
 * defines PB_ANC_DELTA_HOOK and links that module (default
 * build = stock conversion unchanged). Applied here, after the
 * 0x7FFF no-op sentinel check, so the sentinel stays a no-op.
 * fn_0824d420 passes its direct-call gain here UNadjusted and
 * adjusts only its own stored/queued copies, so the delta
 * lands exactly once. No mode selector reaches this function
 * either (args are (gain, ctx)); the ANC delta is applied —
 * see decomp/cwork/pb/b1/NOTES-B1.md. */
int32_t anc_delta_adjust_anc(int32_t);
#endif
uint32_t fn_082fd8ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082fd8ae;
L082fd8ae:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x7FFFu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fd8c2;
L082fd8b8:
#ifdef PB_ANC_DELTA_HOOK
    r0 = (uint32_t)anc_delta_adjust_anc((int32_t)(int16_t)r0);
#endif
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fbecc(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
L082fd8c0:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L082fd8c2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fd8c0;
    return r0;
}
