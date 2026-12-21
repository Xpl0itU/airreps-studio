/*
 * app_fn_08287E66 -- S865 stock function at 0x08287E66.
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
 * (6 pointer-arg accesses, 1 arg fields, 0 global fields); pointer arguments were seeded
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
 * coverage 7/7 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_08287e66__08287e66.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08287c68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287e08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08287e66(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08287e66;
L08287e66:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r5 = r3;
    if (r2 == 0) goto L08287e72;
L08287e6e:
    r0 = ext_08287c68(r0, r1, r2, r3);
L08287e72:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r4;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r5;
    if (r0 == 0) goto L08287e84;
L08287e7c:
    r2 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08287e20(r0, r1, r2, r3);
L08287e84:
    if (r4 == 0) goto L08287e9a;
L08287e86:
    r0 = r4;
    r0 = ext_08287e08(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r3;
L08287e9a:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
