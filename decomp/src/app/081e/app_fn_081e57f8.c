/*
 * app_fn_081e57f8 -- S865 stock function at 0x081E57F8.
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
 * (7 pointer-arg accesses, 0 arg fields, 0 global fields); 82 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 9/9 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e57f8__081e57f8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e57d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267f2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267fac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e57f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e57f8;
L081e57f8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) + 4) = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) + 4) = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) + 4) = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 28)) + 4) = r4;
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000003u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r4;
    r0 = ext_081e57d8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 995));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e5838;
L081e5824:
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = ext_08267fac(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e583c;
L081e582e:
    r1 = 0x0601A99Fu;
    r2 = r4;
L081e5832:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081e5838:
    r0 = r4;
    goto L081e5858;
L081e583c:
    r0 = *(volatile uint32_t *)((_frame + 996));
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r0 = ext_08267f2c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e5850;
L081e584a:
    r1 = 0x0601A9EFu;
    r2 = r4;
    goto L081e5832;
L081e5850:
    r3 = *(volatile uint32_t *)((_frame + 1000));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
L081e5858:
    r3 = *(volatile uint8_t *)((_frame + 995));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
