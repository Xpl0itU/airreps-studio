/*
 * app_fn_082aecd0 -- S865 stock function at 0x082AECD0. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (0 pointer-arg accesses, 0 arg fields, 12 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 7/7 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082aecd0__082aecd0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082aecd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082aecd0;
L082aecd0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14242404u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 836)) = (uint32_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 840)) = (uint16_t)r6;
    r5 = 0x00000007u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r4;
    r8 = 0x00000003u;
L082aece8:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x0000000Cu;
    if (!fZ) goto L082aed0c;
L082aecf4:
    r6 = 0x14242404u;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000003u;
L082aecfc:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = (r4 & 0x000000FFu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + 0x0000000Cu;
    if (!fZ) goto L082aed66;
L082aed08:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082aed0c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 644)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 645)) = (uint8_t)r8;
    r0 = 0x00000120u;
    r0 = ext_08309730(r0, r1, r2, r3);
    r2 = 0x00000120u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 652)) = (uint32_t)r0;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 836));
    r3 = r3 + 0x00000120u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 836)) = (uint16_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 716)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 717)) = (uint8_t)r8;
    r0 = 0x00000120u;
    r0 = ext_08309730(r0, r1, r2, r3);
    r2 = 0x00000120u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 724)) = (uint32_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 838));
    r3 = r3 + 0x00000120u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 838)) = (uint16_t)r3;
    goto L082aece8;
L082aed66:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 788)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 789)) = (uint8_t)r8;
    r0 = 0x00000120u;
    r0 = ext_08309730(r0, r1, r2, r3);
    r2 = 0x00000120u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 796)) = (uint32_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 840));
    r3 = r3 + 0x00000120u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 840)) = (uint16_t)r3;
    goto L082aecfc;
    return r0;
}
