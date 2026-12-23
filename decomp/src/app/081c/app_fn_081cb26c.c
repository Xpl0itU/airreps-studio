/*
 * app_fn_081cb26c -- S865 stock function at 0x081CB26C.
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
 * (0 pointer-arg accesses, 0 arg fields, 2 global fields); 103 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081cb26c__081cb26c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cc65c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ccc78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cb26c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cb26c;
L081cb26c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x14209056u;
    r6 = 0x1420904Cu;
    r8 = 0x0830C21Cu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cb27a:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4 & 0xFFu;
    if (!fZ) goto L081cb286;
L081cb280:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cb286:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r4));
    if (r2 == 0) goto L081cb2ba;
L081cb28a:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r6)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_081cc65c(r0, r1, r2, r3);
    r1 = 0x081CB2D5u;
    { uint64_t _s = (uint64_t)(r6) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r5;
    r0 = ext_081cc530(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309030(r0, r1, r2, r3);
    r3 = 0x0830C23Bu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4));
    r0 = ext_081ccc78(r0, r1, r2, r3);
L081cb2ba:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081cb27a;
    return r0;
}
