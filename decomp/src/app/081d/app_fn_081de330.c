/*
 * app_fn_081DE330 -- S865 stock function at 0x081DE330.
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
 * (4 pointer-arg accesses, 4 arg fields, 0 global fields); pointer arguments were seeded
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
 * section extraction). 28 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_081de330__081de330.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081de330(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081de330;
L081de330:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r2;
    if (r0 == 0) goto L081de352;
L081de338:
    r2 = 0xA2080000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r3 = ((r3 >> 8) & 0x00FF00FFu) | ((r3 << 8) & 0xFF00FF00u);
    r3 = r3 & 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 44)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48)) = (uint32_t)r3;
    r0 = ext_081de118(r0, r1, r2, r3);
L081de352:
    r3 = 0xA2080000u;
    if (r5 == 0) goto L081de36c;
L081de356:
    r4 = (r4 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r4;
L081de35c:
    r0 = ext_081de118(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081de36c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = (r2 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    goto L081de35c;
    return r0;
}
