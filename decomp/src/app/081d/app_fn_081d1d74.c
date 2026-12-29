/*
 * app_fn_081d1d74 -- S865 stock function at 0x081D1D74.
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
 * The full formed gate was then re-run: 104
 * comparable cases in total (gate cases plus the
 * 1 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d1d74__081d1d74.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d1d74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d1d74;
L081d1d74:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x14209B0Au;
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x20F1u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209B19u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x20F2u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209DAEu;
    r2 = 0x00000051u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x20F3u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209D0Du;
    r2 = 0x000000A1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x20F4u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209B2Bu;
    r2 = 0x0141u;
    r0 = 0x20F5u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209C6Cu;
    r2 = 0x000000A1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x20F6u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209E96u;
    r2 = 0x00000055u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x2021u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r1 = 0x14209E70u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x204Au;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000034u;
    r0 = 0x00002300u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 974));
    if (r3 == 0) goto L081d1e26;
L081d1dee:
    r3 = *(volatile uint8_t *)((_frame + 975));
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000008Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 976));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000008Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 977));
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 978));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
L081d1e26:
    r3 = *(volatile uint8_t *)((_frame + 973));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0xFFFFu;
    r0 = 0x00000082u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint8_t *)((_frame + 974));
    r8 = *(volatile uint8_t *)((_frame + 975));
    r9 = *(volatile uint8_t *)((_frame + 976));
    r10 = *(volatile uint8_t *)((_frame + 977));
    r11 = *(volatile uint8_t *)((_frame + 978));
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000008Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000032Cu;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 960));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 952)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 944)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 936)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r11;
    *(volatile uint32_t *)((_frame + 928)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r9;
    r3 = *(volatile uint32_t *)((_frame + 964));
    r1 = 0x06005578u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r7;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
