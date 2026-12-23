/*
 * app_fn_08204d76 -- S865 stock function at 0x08204D76. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (0 pointer-arg accesses, 0 arg fields, 0 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 1/1 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08204d76__08204d76.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc5bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08204d76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08204d76;
L08204d76:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r7 = r1;
    r6 = r2;
    r1 = r4;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000003Cu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 944)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 952)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 960)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r4;
    r1 = r7;
    r4 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = r8;
    r0 = ext_08204d60(r0, r1, r2, r3);
    r1 = r6;
    r0 = r4;
    r6 = 0x00000010u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08204d60(r0, r1, r2, r3);
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 920)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + r6;
    r4 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912);
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r8;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    r0 = ext_081fc5bc(r0, r1, r2, r3);
    r2 = r6;
    r1 = r4;
    r0 = r5;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = ext_08204d60(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
