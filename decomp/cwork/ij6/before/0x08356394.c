/*
 * app_fn_08356394 -- S865 stock function at 0x08356394.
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
 * (13 pointer-arg accesses, 6 arg fields, 0 global fields); 53 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 10/10 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08356394__08356394.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083561b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361e94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08356394(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08356394;
L08356394:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r4 = r0;
    if (r3 != 0) goto L083563e6;
L083563a2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    r3 = (r3 & 0x0000000Du);
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083563e6;
L083563ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083563d6;
L083563b2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083563f2;
L083563b8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083563be:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r1;
    r0 = ext_08361e94(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_083561b8(r0, r1, r2, r3);
L083563d6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 + 0xFFFFFFFFu;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
    }
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L083563e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083563ac;
L083563f0:
    goto L083563b2;
L083563f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = (r3 & 0x00000005u);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000002u;
    }
    if (!fZ) {
        r3 = 0x00000003u;
    }
    goto L083563be;
    return r0;
}
