/*
 * app_fn_082710b8 -- S865 stock function at 0x082710B8.
 *
 * C conversion (Task MU-MW, 2026-12-29) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2run daemon, x86-64-v2 build admitted through
 * gv_admit, 2026-12-29): this record stood coverage-partial
 * with 1 uncovered block(s) after Task MU's sweep
 * (a diagnosed stay of Task GU). Task MU-MW solved the
 * guard condition of each uncovered block with Z3 over
 * the record's modelled path condition (RESULTS-MW
 * Phase 3 adopted route); the solved seeds entered as
 * ordinary ft_formed cases and replayed GREEN through
 * the daemon (run_case), each hitting its target block.
 * The full formed gate was then re-run: 104
 * comparable cases in total (gate cases plus the
 * 1 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_082710b8__082710b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082710b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082710b8;
L082710b8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x0830F803u;
    r1 = 0x0604AFB0u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x14241518u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 21));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    r4 = (r4 | r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 | r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 23));
    r4 = (r4 | r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r4 = (r4 | r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25));
    r4 = (r4 | r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082710ec;
L082710de:
    r0 = 0x0830F803u;
    r1 = 0x0604AF74u;
    r2 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4;
L082710ea:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L082710ec:
    { uint64_t _s = (uint64_t)(r0) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L082710ea;
    return r0;
}
