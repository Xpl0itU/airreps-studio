/*
 * app_fn_08362750 -- S865 stock function at 0x08362750.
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
 * (0 pointer-arg accesses, 0 arg fields, 30 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 1/1 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08362750__08362750.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08362d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08362750(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08362750;
L08362750:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 17)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9)) = (uint8_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint16_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 14)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 186));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 187));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 188));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 189));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 190));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 191));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 193));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 194));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 195));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 196));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint16_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r0 = ext_08362d14(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 184)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
