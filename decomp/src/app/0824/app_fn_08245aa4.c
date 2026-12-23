/*
 * app_fn_08245aa4 -- S865 stock function at 0x08245AA4.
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
 * (0 pointer-arg accesses, 0 arg fields, 12 global fields); 54 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 4/4 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08245aa4__08245aa4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824554c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082458c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245aa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08245aa4;
L08245aa4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1423A680u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    if (r3 == 0) goto L08245b08;
L08245aac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000040u;
    }
    if (fZ) {
        r2 = 0x00000050u;
    }
    if (!fZ) {
        r3 = 0x00000009u;
    }
    if (fZ) {
        r3 = 0x00000006u;
    }
L08245aba:
    r4 = 0x1423A6B0u;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 162)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 163)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 158)) = (uint16_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r6;
    r0 = ext_08245604(r0, r1, r2, r3);
    r3 = 0x00000102u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 950)) = (uint16_t)r3;
    r0 = r4;
    r3 = 0x0D3Fu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 954)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 952)) = (uint8_t)r6;
    r0 = ext_082458c8(r0, r1, r2, r3);
    r3 = 0x0101u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    r0 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    r0 = ext_0824554c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08245b08:
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08245aba;
    return r0;
}
