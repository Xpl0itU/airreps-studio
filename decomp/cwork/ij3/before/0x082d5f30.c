/*
 * app_fn_082d5f30 -- S865 stock function at 0x082D5F30.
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
 * (0 pointer-arg accesses, 0 arg fields, 5 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 8/8 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d5f30__082d5f30.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308f30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309970(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d5f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d5f30;
L082d5f30:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0402445Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    if (r0 == 0) goto L082d5f52;
L082d5f3e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 252));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d5f52;
L082d5f46:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
L082d5f52:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = 0x6004u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d5f80;
L082d5f60:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_08309320(r0, r1, r2, r3);
    if (r0 == 0) goto L082d5f70;
L082d5f68:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308f30(r0, r1, r2, r3);
L082d5f70:
    r0 = r4;
    r0 = ext_083091d0(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082d5f80:
    r0 = r4;
    r0 = ext_08309970(r0, r1, r2, r3);
    goto L082d5f70;
    return r0;
}
