/*
 * app_fn_081D6A90 -- S865 stock function at 0x081D6A90.
 *
 * C conversion (Task FX, 2026-12-21) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FX run, 2026-12-21): this record was one of the
 * 2,552 band-4 rows whose original faulted / never
 * returned on the flat synthetic inputs of Task FV's
 * dual-source probe (no-comparable-cases). Formed-input
 * generation (tools/ft_formed.py, Task FT's mechanism at
 * stratum scale): the input structure was derived from
 * the function's own instruction stream
 * (0 pointer-arg accesses, 0 arg fields, 0 global fields); pointer arguments were seeded
 * with self-consistent formed buffers (pointer fields at
 * formed sub-buffers, scalar/count fields at small
 * profile values, counts matching touched extents,
 * global state fields seeded by absolute pokes where the
 * function's contract reads them). The candidate was
 * built with the Task FW fixes enabled
 * (-fno-isolate-erroneous-paths-dereference and
 * -fno-delete-null-pointer-checks, so GCC does not trap
 * a rendered dereference it can prove invalid; the
 * 2-mod-4 literal-pool prefix surgery where the address
 * requires it; and the VMA link build, so relocations
 * are applied instead of silently dropped by unlinked
 * section extraction). 35 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 1/1 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_081d6a90__081d6a90.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4e2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4e88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4eb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d54e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5630(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d568c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d575c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d57d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d58a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d58fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5904(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d596a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d59a2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d59cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5a80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5be8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5cf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5d74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5dac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5eb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5fac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d695c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d6a90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d6a90;
L081d6a90:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081d4e2c(r0, r1, r2, r3);
    r0 = ext_081d4e88(r0, r1, r2, r3);
    r0 = ext_081d4eb0(r0, r1, r2, r3);
    r0 = ext_081d1ee0(r0, r1, r2, r3);
    r0 = ext_081d54e4(r0, r1, r2, r3);
    r0 = ext_081d4efc(r0, r1, r2, r3);
    r0 = ext_081d5630(r0, r1, r2, r3);
    r0 = ext_081d5fac(r0, r1, r2, r3);
    r0 = ext_081d695c(r0, r1, r2, r3);
    r0 = ext_081d568c(r0, r1, r2, r3);
    r0 = ext_081d5cf0(r0, r1, r2, r3);
    r0 = ext_081d5d74(r0, r1, r2, r3);
    r0 = ext_081d5868(r0, r1, r2, r3);
    r0 = ext_081d575c(r0, r1, r2, r3);
    r0 = ext_081d57d0(r0, r1, r2, r3);
    r0 = ext_081d5808(r0, r1, r2, r3);
    r0 = ext_081d58a8(r0, r1, r2, r3);
    r0 = ext_081d5904(r0, r1, r2, r3);
    r0 = ext_081d58fc(r0, r1, r2, r3);
    r0 = ext_081d596a(r0, r1, r2, r3);
    r0 = ext_081d59a2(r0, r1, r2, r3);
    r0 = ext_081d59cc(r0, r1, r2, r3);
    r0 = ext_081d5a80(r0, r1, r2, r3);
    r0 = ext_081d5b34(r0, r1, r2, r3);
    r0 = ext_081d5be8(r0, r1, r2, r3);
    r0 = ext_081d5dac(r0, r1, r2, r3);
    r0 = ext_081d5eb8(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
