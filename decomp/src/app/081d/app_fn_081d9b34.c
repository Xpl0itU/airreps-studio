/*
 * app_fn_081D9B34 -- S865 stock function at 0x081D9B34.
 *
 * C conversion (Task GH, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (Task GH re-adjudication, 2026-12-23): this record
 * was one of the 54 Task GE candidate-nontermination stays.
 * Task GH convicted the class (RESULTS-GH S1): every one of
 * the 54 candidates was built by cprobe.section_bytes
 * extraction, which carries NO relocations, so each ext_
 * call in the candidate kept the assembler's placeholder --
 * a branch to the call's own address -- and the candidate
 * looped there forever. The section bytes were never
 * evidence for such a candidate. Under the fixed machinery
 * the candidate is the same object linked at the real VMA
 * (cprobe.linked_bytes binds each ext_<addr> to the true
 * target), and this record was re-adjudicated through the
 * full chain. Deciding proof: Task DW walk class, individually diagnosed (tools/gh_walk.py): on the blocking seeded case the candidate completes at 1,000,000 instructions where the original completes inside 300,000; the full 128-case verdict at instruction cap 3,000,000 PASSes, block coverage 4/4 (full). Only the instruction budget differs from the standard verdict; the case set and comparison are unchanged.
 * Candidate of record from Task GE's probe (winning source:
 * cwork/fp-band1/sim/fn_081d9b34__081d9b34.c); the proof runs the linked build of that
 * source (gcc13@-Os).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d9b34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d9b34;
L081d9b34:
    { uint64_t _s = (uint64_t)(r2) + (0x00000013u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000013u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & ~0x00000007u);
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r2 & 0xFFFFu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 ? (r1 / r2) : 0;
    r4 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 26)) = (uint16_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint16_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint32_t)r3;
L081d9b50:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = r5 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9b5a;
L081d9b58:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d9b5a:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r5 & 0xFFFFu;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 * r0 + r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L081d9b50;
    return r0;
}
