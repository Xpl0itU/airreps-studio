/*
 * app_fn_08245b18 -- S865 stock function at 0x08245B18.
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
 * (0 pointer-arg accesses, 0 arg fields, 13 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 1/1 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08245b18__08245b18.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824554c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082455be(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082458c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245b18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08245b18;
L08245b18:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423A6B0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r5;
    }
    if (fZ) {
        r6 = 0x00000003u;
    }
    r3 = r6;
    r7 = 0x00000940u;
    r0 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 158)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 162)) = (uint16_t)r7;
    r0 = ext_08245604(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 554)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 556)) = (uint8_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 558)) = (uint16_t)r7;
    r0 = ext_082455be(r0, r1, r2, r3);
    r3 = 0x00000102u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 950)) = (uint16_t)r3;
    r0 = r4;
    r3 = 0x0D3Fu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 954)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 952)) = (uint8_t)r5;
    r0 = ext_082458c8(r0, r1, r2, r3);
    r3 = 0x0101u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    r3 = 0x1423A680u;
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r0 = ext_0824554c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
