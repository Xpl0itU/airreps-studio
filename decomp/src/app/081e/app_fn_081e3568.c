/*
 * app_fn_081e3568 -- S865 stock function at 0x081E3568.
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
 * (0 pointer-arg accesses, 0 arg fields, 0 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 1/1 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e3568__081e3568.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb628(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cba94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cbcdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e47b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e3568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e3568;
L081e3568:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_081cbcdc(r0, r1, r2, r3);
    r0 = ext_081e47b4(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1012)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 1013)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint16_t *)((_frame + 1014)) = (uint16_t)r3;
    r0 = ext_081cb628(r0, r1, r2, r3);
    r3 = 0x00000077u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081cba94(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
