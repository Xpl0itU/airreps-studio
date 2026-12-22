/*
 * app_fn_0829f5bc -- S865 stock function at 0x0829F5BC.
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
 * (2 pointer-arg accesses, 2 arg fields, 2 global fields); 101 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 10/10 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0829f5bc__0829f5bc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd3f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4380(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829f5bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829f5bc;
L0829f5bc:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = r7;
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L0829f5de;
L0829f5d2:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x0506u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829f5de:
    r4 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    if (r3 != 0) goto L0829f5f0;
L0829f5e4:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x0507u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829f5f0:
    r3 = 0x0832EEC0u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x0000009Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd3f4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    if (r3 != 0) goto L0829f618;
L0829f604:
    r0 = r7;
    r0 = ext_082d4380(r0, r1, r2, r3);
    if (r0 == 0) goto L0829f622;
L0829f60c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r3;
L0829f618:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829f620:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829f622:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829f620;
    return r0;
}
