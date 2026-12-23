/*
 * app_fn_08266a08 -- S865 stock function at 0x08266A08.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GE run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (0 pointer-arg accesses, 0 arg fields, 2 global fields); 113 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08266a08__08266a08.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf610(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08266a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08266a08;
L08266a08:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1424051Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L08266a2a;
L08266a10:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000007u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cf610(r0, r1, r2, r3);
    if (r0 == 0) goto L08266a32;
L08266a1e:
    r3 = 0x08312F05u;
    r2 = 0x08329B7Du;
    r0 = 0x08329B3Au;
    r1 = 0x00000060u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08261b1c(r0, r1, r2, r3);
L08266a2a:
    r3 = 0x0428F000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L08266a2e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08266a32:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = 0x0428F000u;
    r2 = *(volatile uint8_t *)((_frame + 1015));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = *(volatile uint8_t *)((_frame + 1015));
    goto L08266a2e;
    return r0;
}
