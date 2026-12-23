/*
 * app_fn_08228c28 -- S865 stock function at 0x08228C28. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (0 pointer-arg accesses, 0 arg fields, 7 global fields); 142 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 11/11 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08228c28__08228c28.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225e58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08228fa4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08228c28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08228c28;
L08228c28:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1420A09Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 111));
    if (r2 != 0) goto L08228c44;
L08228c34:
    r0 = 0x08338908u;
    r1 = 0x0608EC93u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L08228c40:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08228c44:
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000010u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r3 = 0x14235200u;
    r0 = *(volatile uint32_t *)((_frame + 800));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x1420B108u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_0830a390(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x142352CCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    if (!fZ) goto L08228c94;
L08228c60:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08228cce;
L08228c64:
    r5 = 0x142352C0u;
    r1 = 0x0608ECE9u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x08338908u;
    *(volatile uint8_t *)((_frame + 892)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000014u;
    r0 = ext_08228fa4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L08228c80:
    r3 = 0x142352C1u;
    r0 = 0x08338908u;
    r1 = 0x0608ED66u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08228c40;
L08228c94:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08228cce;
L08228c98:
    r6 = 0x142352C0u;
    r7 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000014u;
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0608ED27u;
    r0 = 0x08338908u;
    *(volatile uint8_t *)((_frame + 888)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 788)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 788)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r7;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    r1 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822644c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r5;
    goto L08228c80;
L08228cce:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08228c80;
L08228cd4:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_08225e58(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x142352C4u;
    }
    if (!fZ) {
        r2 = 0x142352C8u;
    }
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = 0x00000064u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000014u;
    r0 = ext_082fd530(r0, r1, r2, r3);
    goto L08228c80;
    return r0;
}
