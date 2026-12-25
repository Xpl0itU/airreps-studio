/*
 * app_fn_08343e64 -- S865 stock function at 0x08343E64.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); 45 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 5/5 (full).
 * Joint steering drew 1 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08343e64__08343e64.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08343e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08343e64;
L08343e64:
    if (r0 != 0) goto L08343e88;
L08343e66:
    r3 = 0x142094B0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L08343ea0;
L08343e6c:
    r3 = 0xA2060000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r3 = 0xA00D0000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = (r2 >> 16) & 0x000001FFu;
    r1 = (r1 & ~0x000001FFu) | ((r2 << 0) & 0x000001FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r2 = (r2 & ~0x00000F00u) | ((r1 << 8) & 0x00000F00u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r2;
L08343e88:
    r3 = 0xA2060000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r0 = (r0 & 0x00000001u);
    r2 = (r2 & ~0x00000001u) | ((r0 << 0) & 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r2 = (r2 & ~0x00000100u) | ((r0 << 8) & 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    return r0;
L08343ea0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08343e88;
    return r0;
}
