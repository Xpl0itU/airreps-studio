/*
 * app_fn_0821c144 -- S865 stock function at 0x0821C144.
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
 * The full formed gate was then re-run: 81
 * comparable cases in total (gate cases plus the
 * 2 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0821c144__0821c144.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821c144(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821c144;
L0821c144:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000014u;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r3 = 0x000000ABu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r3;
    if (r4 == 0) goto L0821c1a6;
L0821c162:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = 0x0607F067u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint8_t)r3;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000018u;
    r0 = r4 + 0x0000004Cu;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821c1b6;
L0821c198:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = (r2 & ~0x00000004u);
    r3 = (r3 | 0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
L0821c1a6:
    r1 = 0x0607F0D9u;
    r0 = 0x08339484u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821c1b6:
    r2 = (r2 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821c1a6;
L0821c1bc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r0 = ext_08218d48(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1000));
    r1 = 0x0080000Au;
    r0 = r4;
    r0 = ext_08216f7c(r0, r1, r2, r3);
    goto L0821c1a6;
    return r0;
}
