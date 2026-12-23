/*
 * app_fn_081e4ebc -- S865 stock function at 0x081E4EBC. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (0 pointer-arg accesses, 0 arg fields, 3 global fields); 123 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 11/11 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e4ebc__081e4ebc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826774c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b0e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b1a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b55c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e4ebc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e4ebc;
L081e4ebc:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14230330u;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r5 = r0;
    r0 = ext_0826b55c(r0, r1, r2, r3);
    if (r0 != 0) goto L081e4efc;
L081e4ed0:
    r9 = 0x0830E53Du;
    r10 = r6 - 0x00000100u;
L081e4ed8:
    if (r7 != 0) goto L081e4ede;
L081e4eda:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r7;
    goto L081e4efc;
L081e4ede:
    r3 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r7;
    }
    r1 = (uint32_t)(uintptr_t)(_frame + 984);
    r0 = r5;
    r8 = r3;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = ext_0826b0e0(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L081e4f02;
L081e4ef6:
    r0 = 0x0830E518u;
    r0 = ext_0826774c(r0, r1, r2, r3);
L081e4efc:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e4f02:
    r2 = r8;
    r1 = *(volatile uint32_t *)((_frame + 984));
    r0 = r9;
    r0 = ext_0826774c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000FFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if ((fC && !fZ)) goto L081e4f28;
L081e4f14:
    r1 = *(volatile uint32_t *)((_frame + 984));
    r2 = r2 + r6;
L081e4f18:
    r0 = r5;
    r0 = ext_0826b1a0(r0, r1, r2, r3);
    r1 = r8;
    r0 = r5;
    r0 = ext_0826b1f0(r0, r1, r2, r3);
    goto L081e4ed8;
L081e4f28:
    r3 = r3 + 0x00000100u;
    r1 = *(volatile uint32_t *)((_frame + 984));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r2 + r6;
    r0 = r5;
    r0 = ext_0826b1a0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 984));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r1 + r3;
    r1 = r1 + 0x00000100u;
    { int64_t _d = (int64_t)(r1) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r6)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r3 = r10;
    goto L081e4f18;
    return r0;
}
