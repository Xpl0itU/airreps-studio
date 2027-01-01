/*
 * app_fn_082d1942 -- S865 stock function at 0x082D1942.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GT run, 2026-12-25): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (3 pointer-arg accesses, 2 arg fields, 0 global fields); 29 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d1942__082d1942.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d193c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d1942(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d1942;
L082d1942:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_0830a250(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r4 != 0) goto L082d1956;
L082d194e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_083091c0(r0, r1, r2, r3);
L082d1956:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    }
    if (fZ) {
        r6 = 0x00000001u;
    }
    if (!fZ) {
        r6 = r2;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    r0 = ext_083091c0(r0, r1, r2, r3);
    if (r6 == 0) goto L082d1988;
L082d1970:
    r0 = r4 + 0x00000010u;
    r0 = ext_082d193c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_08309d20(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    /* OZ P1-L7 fix (ASM-AUDIT-P1K6 §4.4): stock's matched-path
     * exit tail-calls the veneer 0x8309150 (mov r0, r4; pop.w;
     * b.w @0x082d1984) with r0 = the link pointer; the twin
     * returned the link without the call. r1/r2/r3 here are
     * the mid call's register state (head field, 0, a3).
     * Defect (i) only: the null-link sibcall in this blob is
     * stock's own form and is untouched. */
    return ext_08309150(r0, r1, r2, r3);
L082d1988:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
