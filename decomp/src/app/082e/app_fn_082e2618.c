/*
 * app_fn_082e2618 -- S865 stock function at 0x082E2618.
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
 * The full formed gate was then re-run: 83
 * comparable cases in total (gate cases plus the
 * 1 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e2618__082e2618.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309cf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e2618(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e2618;
L082e2618:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = r0 + r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e2646;
L082e2624:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = (r4 | 0x00000040u);
    }
    r0 = r4;
    r0 = ext_08309cf0(r0, r1, r2, r3);
L082e263c:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309cf0(r0, r1, r2, r3);
L082e2646:
    r1 = 0x08331528u;
    r0 = 0x0832E881u;
    r2 = 0x0656u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e263c;
    return r0;
}
