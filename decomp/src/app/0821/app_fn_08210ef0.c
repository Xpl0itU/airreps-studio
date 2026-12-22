/*
 * app_fn_08210ef0 -- S865 stock function at 0x08210EF0.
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
 * (3 pointer-arg accesses, 2 arg fields, 0 global fields); 80 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08210ef0__08210ef0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e5f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820f264(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210eaa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08210ef0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08210ef0;
L08210ef0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r1;
    r4 = r1;
    r0 = 0x08339484u;
    r1 = 0x060754DCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L08210f3c;
L08210f02:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820f264(r0, r1, r2, r3);
    if (r0 == 0) goto L08210f40;
L08210f0c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 168));
    r0 = ext_0820e5f0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = r0;
    r1 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = ext_0820ec04(r0, r1, r2, r3);
    r3 = (r5 | ~0x0000000Fu);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    r0 = ext_08210eaa(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_08210878(r0, r1, r2, r3);
L08210f3c:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08210f40:
    r0 = r4;
    r0 = ext_08210b1c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210f0c;
L08210f4a:
    goto L08210f3c;
    return r0;
}
