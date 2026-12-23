/*
 * app_fn_0828e8b0 -- S865 stock function at 0x0828E8B0. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (7 pointer-arg accesses, 2 arg fields, 0 global fields); 94 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0828e8b0__0828e8b0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828de10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828e8b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828e8b0;
L0828e8b0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 41));
    r1 = 0x06034EA9u;
    r0 = 0x0830F7D5u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r1;
    if (!fZ) goto L0828e902;
L0828e8d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000060u;
    if (!fZ) goto L0828e8e8;
L0828e8e0:
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = ext_0828e830(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 972));
L0828e8e8:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r3 = 0x00000F00u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137)) = (uint8_t)r3;
    r0 = ext_08279f7c(r0, r1, r2, r3);
L0828e8fe:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828e902:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r0 = ext_0828de10(r0, r1, r2, r3);
    goto L0828e8fe;
    return r0;
}
