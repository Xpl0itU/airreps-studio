/*
 * app_fn_0820c5c0 -- S865 stock function at 0x0820C5C0.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GC run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (0 pointer-arg accesses, 0 arg fields, 0 global fields); 106 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 8/8 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0820c5c0__0820c5c0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082650c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820c5c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820c5c0;
L0820c5c0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r6 = r0;
    r7 = r2;
    r4 = r3;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x06070E0Eu;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338940u;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L0820c60a;
L0820c5dc:
    if (r6 != 0) goto L0820c60a;
L0820c5de:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r6;
    r0 = ext_082650c8(r0, r1, r2, r3);
    if (r0 != 0) goto L0820c60a;
L0820c5ec:
    if (r4 == 0) goto L0820c604;
L0820c5ee:
    r3 = *(volatile uint16_t *)((_frame + 1024));
    r1 = *(volatile uint32_t *)((_frame + 992));
    r2 = r4;
    r1 = r1 + r3;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0820c5fe:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820c604:
    r4 = *(volatile uint16_t *)((_frame + 996));
    goto L0820c5fe;
L0820c60a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820c5fe;
    return r0;
}
