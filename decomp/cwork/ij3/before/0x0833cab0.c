/*
 * app_fn_0833cab0 -- S865 stock function at 0x0833CAB0.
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
 * (0 pointer-arg accesses, 0 arg fields, 1 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 7/7 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0833cab0__0833cab0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ba48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c460(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c7e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833cab0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833cab0;
L0833cab0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L0833cac8;
L0833cab6:
    r3 = 0xE000ED04u;
    r2 = 0x10000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    /* dsb (no observable effect in model) */
    /* isb (no observable effect in model) */
L0833cac6:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833cac8:
    r3 = 0x1420B254u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0833cadc;
L0833cace:
    r1 = 0x060148D7u;
    r2 = 0x0517u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833cadc:
    r0 = ext_0833c7e8(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0833c460(r0, r1, r2, r3);
    r0 = ext_0833ba48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833cab6;
L0833caf0:
    goto L0833cac6;
    return r0;
}
