/*
 * app_fn_0834ae10 -- S865 stock function at 0x0834AE10.
 *
 * C conversion (Task MU-MW, 2026-12-29) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2run daemon, x86-64-v2 build admitted through
 * gv_admit, 2026-12-29): this record stood coverage-partial
 * with 2 uncovered block(s) after Task MU's sweep
 * (a diagnosed stay of Task HM). Task MU-MW solved the
 * guard condition of each uncovered block with Z3 over
 * the record's modelled path condition (RESULTS-MW
 * Phase 3 adopted route); the solved seeds entered as
 * ordinary ft_formed cases and replayed GREEN through
 * the daemon (run_case), each hitting its target block.
 * The full formed gate was then re-run: 23
 * comparable cases in total (gate cases plus the
 * 2 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_0834ae10__0834ae10.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834ac54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834adb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834ae10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834ae10;
L0834ae10:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r5 = r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 284));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 288));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    r4 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = r2;
    r0 = ext_0834ac54(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 992));
    r3 = *(volatile uint32_t *)((_frame + 1000));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834ae52;
L0834ae38:
    r2 = *(volatile uint16_t *)((_frame + 996));
    r3 = *(volatile uint16_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834ae52;
L0834ae44:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0834ae4e:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834ae52:
    r0 = r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r2 = (uint32_t)(uintptr_t)(_frame + 992);
    r1 = r5;
    r0 = ext_0834adb4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834ae4e;
    return r0;
}
