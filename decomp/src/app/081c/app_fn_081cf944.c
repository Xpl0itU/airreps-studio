/*
 * app_fn_081CF944 -- S865 stock function at 0x081CF944.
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
 * full chain. Deciding proof: verify_band extended differential PASS at 128 seeded cases, and Task FQ directed steering covered the remaining blocks (block coverage 10/10, full); every steered case strict-compared equal.
 * Candidate of record from Task GE's probe (winning source:
 * cwork/fp-band1/sim/fn_081cf944__081cf944.c); the proof runs the linked build of that
 * source (gcc13@-Os).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ced78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cf810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cf944(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cf944;
L081cf944:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r5 = r0;
    if (r0 == 0) goto L081cf9b2;
L081cf94c:
    if (r1 == 0) goto L081cf9b2;
L081cf94e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 176));
    if (r6 == 0) goto L081cf9b2;
L081cf954:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 172));
    if (r6 == 0) goto L081cf9b2;
L081cf95a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 186)) = (uint16_t)r3;
    r0 = ext_081cf810(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r2 = 0x000000AFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x000000C1u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_08309810(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 193));
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FDu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cf9a2;
L081cf986:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08309810(r0, r1, r2, r3);
L081cf994:
    r1 = r4;
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081cf9a2:
    r0 = r1;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_081ced78(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081cf986;
L081cf9b0:
    goto L081cf994;
L081cf9b2:
    r0 = ~0x00000077u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
