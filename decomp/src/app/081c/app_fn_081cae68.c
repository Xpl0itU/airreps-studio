/*
 * app_fn_081CAE68 -- S865 stock function at 0x081CAE68.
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
 * proof is cwork/fv/cand/sim/fn_081cae68__081cae68.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca1a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ca424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ca468(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ca518(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081caa9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cae68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cae68;
L081cae68:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081ca468(r0, r1, r2, r3);
    r3 = 0x3DF00000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r7 = r1;
    r0 = ext_081ca518(r0, r1, r2, r3);
    r0 = ext_081caa9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_081ca424(r0, r1, r2, r3);
    r3 = 0x41F00000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ca518(r0, r1, r2, r3);
    r2 = r0;
    r3 = r1;
    r0 = r6;
    r1 = r7;
    r0 = ext_081ca1a8(r0, r1, r2, r3);
    r0 = ext_081caa9c(r0, r1, r2, r3);
    r1 = r4;
    /* OZ P1-L4 fix (ASM-AUDIT-P1K3 §4, C twin only): the
     * post-call frame reloads are volatile (P1-H form),
     * so the frame stays live across the final call and
     * GCC cannot sibling-call it; the compiled blob
     * sibcalled 0x081CAA9C and moved the r1 = r4 write
     * before the branch, so the callee saw the wrong r1.
     * Stock's final exit is bl 0x081CAA9C, mov r1, r4,
     * pop {r4, r6, r7, pc}. The Rust port is clean and
     * byte-untouched. */
    r4 = *(volatile uint32_t *)(_frame + 1008);
    r6 = *(volatile uint32_t *)(_frame + 1012);
    r7 = *(volatile uint32_t *)(_frame + 1016);
    return r0;
}
