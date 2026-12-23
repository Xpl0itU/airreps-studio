/*
 * app_fn_082f96f4 -- S865 stock function at 0x082F96F4. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (0 pointer-arg accesses, 0 arg fields, 6 global fields); 65 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 10/10 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082f96f4__082f96f4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082357e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823592c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f91f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9218(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f96f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f96f4;
L082f96f4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x142470A4u;
    r7 = r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r8 = r0;
    r4 = r1;
    r6 = r3;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f978e;
L082f970a:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + r2;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_082f91f0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 539));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f9786;
L082f9726:
    r3 = 0x14247320u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082f9786;
L082f972c:
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r3 = 0x14247324u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
L082f9736:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 160));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = 0x7FFFu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f9756;
L082f9744:
    r4 = (r4 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r6;
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r6;
    }
L082f9756:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r0 = ext_082f9218(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + r2;
    r0 = 0xE1E0u;
    r0 = ext_082357e8(r0, r1, r2, r3);
    r1 = 0x0609876Eu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r3 = 0xE1E0u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082f9780:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f9786:
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r7;
    goto L082f9736;
L082f978e:
    r0 = r2;
    r1 = 0x0609871Du;
    r0 = ext_0823592c(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
    goto L082f9780;
    return r0;
}
