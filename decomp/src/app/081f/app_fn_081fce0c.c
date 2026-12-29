/*
 * app_fn_081fce0c -- S865 stock function at 0x081FCE0C.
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
 * The full formed gate was then re-run: 114
 * comparable cases in total (gate cases plus the
 * 2 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_081fce0c__081fce0c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fca3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcbb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fce0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fce0c;
L081fce0c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r0 = ext_08309ea0(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r0 = r3;
    r0 = ext_081fca3c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r0 != 0) goto L081fce3e;
L081fce2a:
    r0 = 0x08338D68u;
    r1 = 0x06053B44u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L081fce3a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fce3e:
    r1 = 0x06053B97u;
    r0 = 0x08338D68u;
    r6 = 0x142319C8u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fce6e;
L081fce58:
    r0 = ext_081fcb78(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_081fcb3c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    if (r0 == 0) goto L081fce6e;
L081fce66:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fcbb4(r0, r1, r2, r3);
L081fce6e:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fce3a;
    return r0;
}
