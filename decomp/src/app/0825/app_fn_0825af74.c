/*
 * app_fn_0825AF74 -- S865 stock function at 0x0825AF74.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FX, formed-input at stratum scale):
 * formed cases compared identical but the one-change-at-
 * a-time steering sweep could not draw the remaining
 * blocks. Task FZ widened the steering vocabulary to
 * JOINT values (tools/ft_formed.py): the predicates of
 * the branches gating each uncovered block were read off
 * the function's own compare instructions and solved
 * jointly over the derived structure's scalar fields,
 * globals, nested fields and scalar arguments, with
 * callee-return variation through the runner's call
 * model where an arm sits behind a call's return value.
 * Joint steering drew 1 case(s) (1 passed) with assignments over arg0, ret0x8263b0c; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0825af74__0825af74.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd96c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e02c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf4b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825af74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825af74;
L0825af74:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830AF1Fu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r1;
    r1 = r3;
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + 6));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r1 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r1;
    r4 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r5 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    if (r2 == 0) goto L0825afde;
L0825afa6:
    r3 = 0x1423B298u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L0825afaa:
    r0 = ext_08263b0c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 976)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r2 = 0x00007100u;
    if (r0 == 0) goto L0825afee;
L0825afba:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825afbc:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf4b8(r0, r1, r2, r3);
    r0 = 0x142078C0u;
    r0 = ext_081fd96c(r0, r1, r2, r3);
    r0 = ext_0825e02c(r0, r1, r2, r3);
    r0 = 0x0825A149u;
    r0 = ext_0825c564(r0, r1, r2, r3);
    r1 = 0x142078D0u;
    r0 = 0x00000028u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa474(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825afde:
    r1 = 0x060B7330u;
    r2 = 0x0975u;
    r0 = r1 + 0x0000005Cu;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L0825afaa;
L0825afee:
    r1 = 0x00000094u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825afbc;
    return r0;
}
