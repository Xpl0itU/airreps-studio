/*
 * app_fn_081f9894 -- S865 stock function at 0x081F9894.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 4 global fields); 36 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 12/12 (full).
 * Joint steering drew 1 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): callee-return object field steering (E-PROV callret).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_081f9894__081f9894.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f9878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259824(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f9894(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f9894;
L081f9894:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08259824(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f98d0;
L081f989e:
    r0 = ext_08225ed0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r2 == 0) goto L081f98ac;
L081f98a8:
    r3 = (r3 | 0x00000080u);
L081f98ac:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    if (r1 == 0) goto L081f98b6;
L081f98b2:
    r2 = (r2 | 0x00000080u);
L081f98b6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r4 == 0) goto L081f98c0;
L081f98bc:
    r1 = (r1 | 0x00000080u);
L081f98c0:
    r4 = 0x142313A8u;
    if (r0 != 0) goto L081f98d2;
L081f98c4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
L081f98c8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r1;
    r0 = ext_081f9878(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r0;
L081f98d0:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f98d2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    goto L081f98c8;
    return r0;
}
