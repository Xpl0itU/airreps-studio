/*
 * app_fn_081ed13c -- S865 stock function at 0x081ED13C.
 *
 * C conversion (Task MU-MW, 2026-12-29) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2run daemon, x86-64-v2 build admitted through
 * gv_admit, 2026-12-29): this record stood coverage-partial
 * with 1 uncovered block(s) after Task MU's sweep
 * (a diagnosed stay of Task HB). Task MU-MW solved the
 * guard condition of each uncovered block with Z3 over
 * the record's modelled path condition (RESULTS-MW
 * Phase 3 adopted route); the solved seeds entered as
 * ordinary ft_formed cases and replayed GREEN through
 * the daemon (run_case), each hitting its target block.
 * The full formed gate was then re-run: 36
 * comparable cases in total (gate cases plus the
 * 1 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_081ed13c__081ed13c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ed13c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ed13c;
L081ed13c:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (r0 == 0) goto L081ed150;
L081ed140:
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L081ed152;
L081ed14a:
    r0 = ext_08308fb0(r0, r1, r2, r3);
L081ed14e:
    r0 = r0 & 0xFFFFu;
L081ed150:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ed152:
    r0 = ext_08308d30(r0, r1, r2, r3);
    goto L081ed14e;
    return r0;
}
