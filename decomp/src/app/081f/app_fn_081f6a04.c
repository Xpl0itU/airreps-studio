/*
 * app_fn_081F6A04 -- S865 stock function at 0x081F6A04.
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
 * full chain. Deciding proof: the formed-input chain (tools/ft_formed.py with the Task FW build fixes, Task DY frame relativization, entry APSR declared 0, Task FZ joint steering, VMA link build): 28 formed cases completed on the original and compared identical on the candidate; block coverage 5/5 (full).
 * Candidate of record from Task GE's probe (winning source:
 * cwork/fp-band1/sim/fn_081f6a04__081f6a04.c); the proof runs the linked build of that
 * source (gcc13@-Os).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed058(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7592(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f6a04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f6a04;
L081f6a04:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    r4 = r0;
    if (r0 == 0) goto L081f6a4c;
L081f6a14:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    if (r2 == 0) goto L081f6a4c;
L081f6a1a:
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    r0 = ext_081ed058(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000001Cu;
    r0 = ext_081f7592(r0, r1, r2, r3);
L081f6a48:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f6a4c:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f6a48;
    return r0;
}
