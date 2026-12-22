/*
 * app_fn_0822c200 -- S865 stock function at 0x0822C200.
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
 * (4 pointer-arg accesses, 2 arg fields, 1 global fields); 57 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 9/9 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0822c200__0822c200.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd35c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd9d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dda5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822c200(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822c200;
L0822c200:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    if ((!fC || fZ)) goto L0822c240;
L0822c208:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r0 = ext_08305484(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_081dd9d4(r0, r1, r2, r3);
    r0 = ext_081dda5c(r0, r1, r2, r3);
L0822c218:
    r3 = r5;
    r5 = 0x142353F0u;
    r2 = 0x08311C5Eu;
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_081cd214(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0822c244;
L0822c232:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
L0822c236:
    r3 = (r3 | 0x00000080u);
L0822c23a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822c240:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822c218;
L0822c244:
    r2 = 0x0822BEBBu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cd35c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c236;
L0822c256:
    r3 = (r3 | 0x00000040u);
    goto L0822c23a;
    return r0;
}
