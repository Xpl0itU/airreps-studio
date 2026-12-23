/*
 * app_fn_08288f1c -- S865 stock function at 0x08288F1C.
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
 * (10 pointer-arg accesses, 3 arg fields, 0 global fields); 65 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08288f1c__08288f1c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08288f1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08288f1c;
L08288f1c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r0 = 0x0832D44Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = r1;
    r5 = r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r1 = 0x0832D45Cu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08288f5e;
L08288f36:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = 0x08310E85u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000016u;
    }
    if (!fZ) {
        r3 = 0x00000015u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = ext_083063e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
    if (r0 != 0) goto L08288f56;
L08288f52:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
L08288f54:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08288f56:
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08288f54;
L08288f5e:
    r0 = 0x03FFFFF1u;
    goto L08288f54;
    return r0;
}
