/*
 * app_fn_08233368 -- S865 stock function at 0x08233368.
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
 * (6 pointer-arg accesses, 0 arg fields, 1 global fields); 12 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 7/7 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08233368__08233368.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08233368(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08233368;
L08233368:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r3;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r7 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    r6 = r4;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L0823337a:
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08233398;
L0823337e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r6;
    r3 = 0x1423553Cu;
    r1 = 0x0830EECCu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    if (r0 != 0) goto L082333a2;
L0823338e:
    r3 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
L08233394:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08233398:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r4 << 3)));
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r6 = r6 + r0;
    goto L0823337a;
L082333a2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    goto L08233394;
    return r0;
}
