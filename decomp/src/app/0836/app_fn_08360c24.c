/*
 * app_fn_08360c24 -- S865 stock function at 0x08360C24.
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
 * (13 pointer-arg accesses, 2 arg fields, 0 global fields); 29 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08360c24__08360c24.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08360c24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08360c24;
L08360c24:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = r1;
    r1 = r2;
    r0 = ext_0835e764(r0, r1, r2, r3);
    r3 = 0x0003BFC3u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08360c5e;
L08360c38:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x0000001Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & ~0x0000001Fu);
    r2 = r2 ? (r0 / r2) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    r2 = (r2 >> 8) & 0x0000001Fu;
    r3 &= ~0x00000080u;
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r2;
L08360c54:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 &= ~0x00000040u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08360c5e:
    { int64_t _d = (int64_t)(r0) - (0x00258000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00258000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08360c84;
L08360c64:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r1 = (r1 & ~0x0000001Fu);
    r3 = 0x0000012Cu;
    r3 = r3 ? (r0 / r3) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = (r3 >> 8) & 0x0000001Fu;
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    goto L08360c54;
L08360c84:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & ~0x0000001Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r1;
    goto L08360c54;
    return r0;
}
