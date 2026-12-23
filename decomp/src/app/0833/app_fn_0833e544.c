/*
 * app_fn_0833E544 -- S865 stock function at 0x0833E544.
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
 * full chain. Deciding proof: verify_band extended differential, 128 seeded cases PASS, block coverage 9/9 (full).
 * Candidate of record from Task GE's probe (winning source:
 * cwork/fp-band1/sim/fn_0833e544__0833e544.c); the proof runs the linked build of that
 * source (gcc13@-Os).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833d9ee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833e544(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833e544;
L0833e544:
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r0;
    if ((fC && !fZ)) goto L0833e564;
L0833e54e:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0833e572;
L0833e556:
    r3 = 0x1420B324u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L0833e55a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_0833d9ee(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0833e562:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833e564:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0833e56c;
L0833e568:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0833e572;
L0833e56c:
    r3 = 0x1420B320u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0833e55a;
L0833e572:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833e562;
    return r0;
}
