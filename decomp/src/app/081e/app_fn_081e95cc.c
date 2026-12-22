/*
 * app_fn_081e95cc -- S865 stock function at 0x081E95CC.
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
 * (6 pointer-arg accesses, 4 arg fields, 4 global fields); 45 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 8/8 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e95cc__081e95cc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e9544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e95cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e95cc;
L081e95cc:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    if (r0 == 0) goto L081e9624;
L081e95d2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    if (r0 == 0) goto L081e9626;
L081e95d6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e9624;
L081e95dc:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    if (r4 == 0) goto L081e962a;
L081e95e0:
    r6 = 0x142304A0u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 6)) = (uint16_t)r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r1 & 0xFFu;
    r0 = ext_08294370(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Au;
    *(volatile uint32_t *)((_frame + 1000)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r4;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = r4;
    r0 = ext_081e9544(r0, r1, r2, r3);
L081e9624:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e9626:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e962a:
    r0 = 0x03FFFFF1u;
    goto L081e9626;
    return r0;
}
