/*
 * app_fn_08286314 -- S865 stock function at 0x08286314.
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
 * (7 pointer-arg accesses, 4 arg fields, 0 global fields); 79 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 12/12 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08286314__08286314.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286b18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08286314(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08286314;
L08286314:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x0830F7BFu;
    r5 = r1;
    r3 = r1;
    r4 = r2;
    r1 = 0x06039BFCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08286348;
L0828632c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 & ~0x00000004u);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint8_t)r3;
L0828633a:
    if (r0 == 0) goto L08286374;
L0828633c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    if (r3 == 0) goto L08286374;
L08286342:
    r0 = ext_08286b18(r0, r1, r2, r3);
    goto L08286374;
L08286348:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08286358;
L0828634c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = (r3 & ~0x00000008u);
L08286352:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    goto L0828633a;
L08286358:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08286364;
L0828635c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = (r3 & ~0x00000020u);
    goto L08286352;
L08286364:
    r2 = 0x060E0D83u;
    r3 = 0x00000164u;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08286374:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
