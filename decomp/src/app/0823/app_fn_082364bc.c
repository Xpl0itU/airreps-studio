/*
 * app_fn_082364bc -- S865 stock function at 0x082364BC. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (7 pointer-arg accesses, 3 arg fields, 0 global fields); 21 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082364bc__082364bc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082364bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082364bc;
L082364bc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint32_t)r1;
    if (r3 == 0) goto L082364ca;
L082364c4:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082364ee;
L082364c8:
    return r0;
L082364ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r3 = r3 - 0x00000002u;
    r3 = r3 & 0xFFu;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000008u;
    }
    if (!fZ) {
        r1 = 0x00000004u;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = 0x083155BAu;
    }
    if ((!fC || fZ)) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    }
    if ((fC && !fZ)) {
        r3 = 0x00000010u;
    }
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r1 & 0xFFFFu));
L082364ea:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    return r0;
L082364ee:
    r3 = 0x00000400u;
    goto L082364ea;
    return r0;
}
