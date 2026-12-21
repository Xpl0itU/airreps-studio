/*
 * app_fn_0823CC20 -- S865 stock function at 0x0823CC20.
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
 * (0 pointer-arg accesses, 0 arg fields, 1 global fields); pointer arguments were seeded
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
 * section extraction). 103 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_0823cc20__0823cc20.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823cc20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823cc20;
L0823cc20:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    *(volatile uint32_t *)((_frame + 1000)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r2;
    *(volatile uint8_t *)((_frame + 1012)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 1013)) = (uint8_t)r1;
    r0 = 0x08339238u;
    *(volatile uint8_t *)((_frame + 1014)) = (uint8_t)r2;
    r1 = 0x0609D453u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1015)) = (uint8_t)r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0xE000ED00u;
    r0 = 0x14239EECu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 == 0) goto L0823cc70;
L0823cc50:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r4;
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Cu;
    r0 = ext_08308bb0(r0, r1, r2, r3);
L0823cc5c:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823cc6c;
L0823cc60:
    r3 = r0;
    r1 = 0x0609D4B4u;
    r0 = 0x08339238u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L0823cc6c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823cc70:
    r2 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_08308e70(r0, r1, r2, r3);
    goto L0823cc5c;
    return r0;
}
