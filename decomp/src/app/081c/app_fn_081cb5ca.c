/*
 * app_fn_081CB5CA -- S865 stock function at 0x081CB5CA.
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
 * full chain. Deciding proof: verify_band extended differential PASS at 128 seeded cases, and Task FQ directed steering covered the remaining blocks (block coverage 7/7, full); every steered case strict-compared equal.
 * Candidate of record from Task GE's probe (winning source:
 * cwork/fp-band1/sim/fn_081cb5ca__081cb5ca.c); the proof runs the linked build of that
 * source (gcc13@-Os).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc0d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cb5ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cb5ca;
L081cb5ca:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    if ((fC && !fZ)) goto L081cb608;
L081cb5d2:
    { int64_t _d = (int64_t)(r1) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000012u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cb608;
L081cb5d6:
    r3 = 0x14209056u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r0));
    if (r3 == 0) goto L081cb60e;
L081cb5dc:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r3 = 0x14208FDCu;
    r0 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2))) = (uint8_t)r5;
    r3 = 0x14208FC0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4)) = (uint8_t)r5;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r3 = 0x0830C1D0u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 2)));
    r3 = 0x0830C24Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    r0 = ext_081cc0d4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cb604:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cb608:
    r0 = ~0x00000003u;
    goto L081cb604;
L081cb60e:
    r0 = ~0x00000001u;
    goto L081cb604;
    return r0;
}
