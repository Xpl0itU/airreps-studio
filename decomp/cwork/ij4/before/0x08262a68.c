/*
 * app_fn_08262a68 -- S865 stock function at 0x08262A68.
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
 * (5 pointer-arg accesses, 2 arg fields, 0 global fields); 80 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 4/4 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08262a68__08262a68.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820bba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08262a68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08262a68;
L08262a68:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_0820bba0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 == 0) goto L08262aa0;
L08262a78:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
L08262a7a:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 996)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r5;
    r1 = 0x060BF317u;
    r0 = 0x08338C18u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x08329406u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r2;
    r0 = r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r3;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08262aa0:
    r2 = 0xFFFFu;
    goto L08262a7a;
    return r0;
}
